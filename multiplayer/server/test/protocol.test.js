import test from "node:test";
import assert from "node:assert/strict";
import { hashPassword, verifyPassword } from "../src/server.js";

test("passwords are salted and can be verified", async () => {
  const first = await hashPassword("secret-room");
  const second = await hashPassword("secret-room");
  assert.notEqual(first.salt, second.salt);
  assert.notEqual(first.hash, second.hash);
  assert.equal(await verifyPassword("secret-room", first), true);
  assert.equal(await verifyPassword("wrong", first), false);
});
