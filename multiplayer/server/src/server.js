import { createServer } from "node:http";
import { randomBytes, randomUUID, scrypt as scryptCallback, timingSafeEqual } from "node:crypto";
import { promisify } from "node:util";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";
import { WebSocketServer, WebSocket } from "ws";

const scrypt = promisify(scryptCallback);
const PORT = Number(process.env.PORT ?? 8787);
const MAX_ROOMS = Number(process.env.MAX_ROOMS ?? 500);
const MAX_PLAYERS_PER_ROOM = Number(process.env.MAX_PLAYERS_PER_ROOM ?? 16);
const MAX_MESSAGE_BYTES = 16 * 1024;
const PROTOCOL_VERSION = 1;
const rooms = new Map();
const clients = new Set();

function send(ws, type, payload = {}, requestId) {
  if (ws.readyState !== WebSocket.OPEN) return;
  ws.send(JSON.stringify({ v: PROTOCOL_VERSION, type, payload, ...(requestId ? { requestId } : {}) }));
}

function replyError(ws, code, message, requestId) {
  send(ws, "error", { code, message }, requestId);
}

function safeText(value, max) {
  return typeof value === "string" && value.trim().length > 0 && value.length <= max;
}

function makeRoomCode() {
  const alphabet = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
  let code = "";
  const bytes = randomBytes(6);
  for (const byte of bytes) code += alphabet[byte % alphabet.length];
  return code;
}

async function hashPassword(password, salt = randomBytes(16)) {
  const derived = await scrypt(password, salt, 64);
  return { salt: salt.toString("hex"), hash: Buffer.from(derived).toString("hex") };
}

async function verifyPassword(password, stored) {
  const actual = Buffer.from((await scrypt(password, Buffer.from(stored.salt, "hex"), 64)));
  const expected = Buffer.from(stored.hash, "hex");
  return actual.length === expected.length && timingSafeEqual(actual, expected);
}

function publicRoom(room) {
  return {
    code: room.code,
    name: room.name,
    players: room.players.size,
    capacity: room.capacity,
    gameVersion: room.gameVersion,
    protocolVersion: PROTOCOL_VERSION,
    locked: Boolean(room.password)
  };
}

function broadcast(room, type, payload, except) {
  for (const player of room.players.values()) {
    if (player.ws !== except) send(player.ws, type, payload);
  }
}

function removeFromRoom(ws) {
  const room = rooms.get(ws.roomCode);
  if (!room) return;
  const player = room.players.get(ws.playerId);
  room.players.delete(ws.playerId);
  ws.roomCode = undefined;
  ws.playerId = undefined;
  if (player) broadcast(room, "player_left", { playerId: player.id });
  if (room.players.size === 0) rooms.delete(room.code);
}

async function handleMessage(ws, raw) {
  let message;
  try {
    message = JSON.parse(raw.toString());
  } catch {
    return replyError(ws, "BAD_JSON", "Mensaje JSON inválido.");
  }

  if (!message || message.v !== PROTOCOL_VERSION || !safeText(message.type, 32) ||
      !safeText(message.requestId, 64) || (message.payload !== undefined &&
      (typeof message.payload !== "object" || message.payload === null || Array.isArray(message.payload)))) {
    return replyError(ws, "BAD_MESSAGE", "Formato o versión de protocolo no válida.", message?.requestId);
  }

  const p = message.payload ?? {};
  const requestId = message.requestId;

  switch (message.type) {
    case "hello": {
      if (!["2.2081", "2.2091"].includes(p.gameVersion) ||
          !["ios", "android", "windows"].includes(p.platform) ||
          !safeText(p.playerName, 24)) {
        return replyError(ws, "INCOMPATIBLE_CLIENT", "Versión, plataforma o nombre no admitido.", requestId);
      }
      ws.gameVersion = p.gameVersion;
      ws.platform = p.platform;
      ws.playerName = p.playerName.trim();
      ws.playerId = randomUUID();
      send(ws, "welcome", {
        playerId: ws.playerId,
        protocolVersion: PROTOCOL_VERSION,
        supportedGameVersions: ["2.2081", "2.2091"],
        crossVersionRooms: true
      }, requestId);
      break;
    }
    case "create_room": {
      if (!ws.playerId) return replyError(ws, "HELLO_REQUIRED", "Primero debes identificarte.", requestId);
      if (ws.roomCode) return replyError(ws, "ALREADY_IN_ROOM", "Ya estás en una sala.", requestId);
      if (rooms.size >= MAX_ROOMS) return replyError(ws, "SERVER_FULL", "No hay espacio para más salas.", requestId);
      if (!safeText(p.name, 32)) return replyError(ws, "INVALID_ROOM", "Nombre de sala inválido.", requestId);
      const capacity = Number.isInteger(p.capacity) ? Math.min(16, Math.max(2, p.capacity)) : 8;
      let code;
      do { code = makeRoomCode(); } while (rooms.has(code));
      const password = safeText(p.password, 64) ? await hashPassword(p.password) : undefined;
      const room = {
        code, name: p.name.trim(), capacity, password,
        gameVersion: ws.gameVersion, players: new Map()
      };
      rooms.set(code, room);
      room.players.set(ws.playerId, { id: ws.playerId, name: ws.playerName, ws, gameVersion: ws.gameVersion });
      ws.roomCode = code;
      send(ws, "room_created", { room: publicRoom(room), playerId: ws.playerId }, requestId);
      break;
    }
    case "join_room": {
      if (!ws.playerId) return replyError(ws, "HELLO_REQUIRED", "Primero debes identificarte.", requestId);
      if (ws.roomCode) return replyError(ws, "ALREADY_IN_ROOM", "Ya estás en una sala.", requestId);
      const code = typeof p.code === "string" ? p.code.toUpperCase() : "";
      const room = rooms.get(code);
      if (!room) return replyError(ws, "ROOM_NOT_FOUND", "No se encontró la sala.", requestId);
      if (room.players.size >= room.capacity) return replyError(ws, "ROOM_FULL", "La sala está llena.", requestId);
      if (room.password && (!safeText(p.password, 64) || !(await verifyPassword(p.password, room.password)))) {
        return replyError(ws, "BAD_PASSWORD", "Contraseña incorrecta.", requestId);
      }
      const existing = [...room.players.values()].map(({ id, name, gameVersion }) => ({ id, name, gameVersion }));
      room.players.set(ws.playerId, { id: ws.playerId, name: ws.playerName, ws, gameVersion: ws.gameVersion });
      ws.roomCode = code;
      send(ws, "room_joined", { room: publicRoom(room), players: existing }, requestId);
      broadcast(room, "player_joined", {
        player: { id: ws.playerId, name: ws.playerName, gameVersion: ws.gameVersion }
      }, ws);
      break;
    }
    case "leave_room":
      removeFromRoom(ws);
      send(ws, "left_room", {}, requestId);
      break;
    case "list_rooms": {
      const visible = [...rooms.values()].filter(room => !room.password).map(publicRoom);
      send(ws, "room_list", { rooms: visible }, requestId);
      break;
    }
    case "player_state": {
      const room = rooms.get(ws.roomCode);
      if (!room) return replyError(ws, "NOT_IN_ROOM", "No estás en una sala.", requestId);
      if (typeof p.progress !== "number" || !Number.isFinite(p.progress) ||
          p.progress < 0 || p.progress > 100 || !safeText(p.levelId, 32)) {
        return replyError(ws, "INVALID_STATE", "Estado de partida inválido.", requestId);
      }
      broadcast(room, "player_state", {
        playerId: ws.playerId,
        levelId: p.levelId,
        progress: p.progress,
        isDead: Boolean(p.isDead),
        gameVersion: ws.gameVersion
      }, ws);
      break;
    }
    case "chat": {
      const room = rooms.get(ws.roomCode);
      if (!room) return replyError(ws, "NOT_IN_ROOM", "No estás en una sala.", requestId);
      if (!safeText(p.text, 300)) return replyError(ws, "INVALID_CHAT", "Mensaje vacío o demasiado largo.", requestId);
      broadcast(room, "chat", { playerId: ws.playerId, name: ws.playerName, text: p.text.trim() });
      break;
    }
    case "ping":
      send(ws, "pong", { serverTime: Date.now() }, requestId);
      break;
    default:
      replyError(ws, "UNKNOWN_TYPE", "Tipo de mensaje desconocido.", requestId);
  }
}

const httpServer = createServer((req, res) => {
  if (req.url === "/health") {
    res.writeHead(200, { "content-type": "application/json" });
    res.end(JSON.stringify({ ok: true, protocolVersion: PROTOCOL_VERSION, rooms: rooms.size }));
    return;
  }
  res.writeHead(404);
  res.end("Not found");
});

const wss = new WebSocketServer({ server: httpServer, maxPayload: MAX_MESSAGE_BYTES });
wss.on("connection", ws => {
  clients.add(ws);
  ws.on("message", raw => {
    handleMessage(ws, raw).catch(() => replyError(ws, "INTERNAL_ERROR", "Error interno."));
  });
  ws.on("close", () => {
    removeFromRoom(ws);
    clients.delete(ws);
  });
  ws.on("error", () => {
    removeFromRoom(ws);
    clients.delete(ws);
  });
});

if (process.argv[1] && pathToFileURL(resolve(process.argv[1])).href === import.meta.url) {
  httpServer.listen(PORT, "0.0.0.0", () => {
    console.log(`Demian Multiplayer server listening on :${PORT}`);
  });
}

export { hashPassword, verifyPassword, httpServer, wss };
