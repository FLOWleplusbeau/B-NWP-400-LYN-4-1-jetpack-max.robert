<div align="center">

# Jetpack
### Epitech - Network Programming | Year 2

![Language](https://img.shields.io/badge/language-C%2B%2B-blue?style=for-the-badge)
![Year](https://img.shields.io/badge/year-2025-lightgrey?style=for-the-badge)
![Grade](https://img.shields.io/badge/grade-5%2F5_tests-brightgreen?style=for-the-badge)

</div>

Networked Jetpack Joyride clone in C++17. A server manages the game state for up to 4 players; a graphical client connects and renders the game using SFML. Communication uses a custom binary packet protocol over TCP.

## How it works

```
common/
  Packet.cpp/hpp          binary serialization (int, float, string)
  PacketArena.cpp/hpp     outgoing packet queue per client
  Socket.cpp/hpp          TCP socket wrapper
  CommandFactory.hpp      maps PacketType -> command handler
  Tile.cpp/hpp            map tile representation
  state/
    GameState.cpp/hpp     shared game state (players, coins, map)
    PlayerState.cpp/hpp   per-player position, velocity, collision
  command/                shared command implementations
server/
  Server.cpp/hpp          poll loop, client management, game loop
  ClientHandler.cpp/hpp   per-client read/write state
  command/                server-side command handlers
client/
  Client.cpp/hpp          server connection, packet dispatch
  graphics/
    SFML.cpp              main render loop
    PlayerGraphic.cpp     player sprite + animation
    CoinGraphic.cpp       coin sprite
    TrapGraphic.cpp       zapper/trap sprite
  command/                client-side command handlers
maps/                     map files (tile layout)
```

The server runs at 60Hz (`COMM_REFRESH_RATE`). It uses `poll` on the listening socket and all connected client fds. The game progresses through three phases: lobby (waiting for all players to send `READY`), game (physics + collision loop), and end (broadcast scores, clean up). Each phase has its own `handleSendPackets*` method that decides what to broadcast.

`Packet` serializes primitives into a `std::vector<char>` buffer with sequential `write*`/`read*` methods. `PacketArena` queues outgoing packets per client and flushes them each tick. `CommandFactory` is a template that maps `PacketType` enum values to handler functions — both server and client have their own factory instance with different registered handlers.

## Build & Run

```bash
make
./jetpack_server <port> <map>
./jetpack_client <host> <port>
```

The map file defines the level as a grid of tiles (coins, traps, empty space). Up to 4 clients can connect before the game starts.

## A few things worth noting

`PlayerState` handles collision detection against the tile map directly: it checks the player's bounding box against surrounding tiles each tick, returning a `CollisionInfo` struct that distinguishes coin collisions (collect + score) from trap collisions (death). The server then broadcasts the appropriate packet (`COLLECT_COIN` or `DEAD`).

The `Packet` read/write cursor (`readOffset`) advances with each call, so packets are consumed sequentially in the order they were written. This means the sender and receiver must agree on field order exactly — no length-prefix or type tag per field.

`Socket` wraps the raw TCP fd and handles both blocking `send`/`recv` and non-blocking `poll`-based reads. The server never blocks waiting for a single client; slow clients fall behind and catch up on the next tick.

---

Built as part of my Epitech curriculum (Promo 2028, Lyon).
Group project with Max Robert.
Check the rest of my projects at [github.com/FLOWleplusbeau](https://github.com/FLOWleplusbeau).
