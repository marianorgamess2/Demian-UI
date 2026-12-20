# Demian Multiplayer — servidor inicial

Servidor WebSocket de salas para los clientes Geode 2.2081 y 2.2091. Los dos clientes negocian el mismo protocolo independiente de la versión interna del juego.

## Ejecutar localmente

Requiere Node.js 20 o superior.

```sh
npm install
npm test
npm start
```

El servidor escucha en el puerto 8787 por defecto y expone `GET /health`.

## Mensajes iniciales

Cada mensaje usa `{ "v": 1, "type": "...", "requestId": "...", "payload": {} }`.

1. `hello`: identifica jugador, plataforma y versión GD.
2. `create_room`: crea sala pública o protegida con contraseña.
3. `join_room`: entra con código y contraseña opcional.
4. `list_rooms`: devuelve salas públicas.
5. `player_state`: retransmite nivel/progreso/estado de muerte.
6. `chat`: retransmite mensajes dentro de la sala.
7. `leave_room` y `ping`.

## Seguridad y despliegue

- Las contraseñas se derivan con scrypt y salt aleatorio; nunca se guardan en texto plano.
- El servidor limita el tamaño de cada mensaje y valida los campos principales.
- En producción debe publicarse detrás de un proxy TLS y aceptar conexiones WSS, no exponer WebSocket sin cifrar.
- Este prototipo aún necesita límites de frecuencia por jugador, persistencia, moderación, autenticación y pruebas de carga antes de abrirlo al público.

## Estado

Prototipo de servidor y protocolo v1. Todavía no incluye el mod cliente Geode, interfaz de juego, servidor desplegado ni archivos `.geode`.
