'use strict';

const dgram = require('dgram');

const PORT = 7777;
const PACKET_SIZE = 20; // uint32 id + float x,y,z + float rotation
const TIMEOUT_MS = 5000;

/** @typedef {{address:string,port:number,state:Buffer,lastSeen:number}} Client */
/** @type {Map<number, Client>} */
const clients = new Map();
const server = dgram.createSocket('udp4');

server.on('error', (err) => {
  console.error(`[server] ${err.message}`);
  server.close();
});

server.on('message', (msg, rinfo) => {
  if (msg.length < PACKET_SIZE) return;
  const id = msg.readUInt32LE(0);

  clients.set(id, {
    address: rinfo.address,
    port: rinfo.port,
    state: Buffer.from(msg.subarray(0, PACKET_SIZE)),
    lastSeen: Date.now(),
  });

  for (const [cid, c] of clients) {
    if (cid === id) continue;
    server.send(msg, c.port, c.address, () => {});
  }
});

server.on('listening', () => {
  const a = server.address();
  console.log(`[server] UDP ${a.address}:${a.port}`);
});

server.bind(PORT);

setInterval(() => {
  const now = Date.now();
  for (const [k, v] of clients) if (now - v.lastSeen > TIMEOUT_MS) clients.delete(k);
}, 1000);
