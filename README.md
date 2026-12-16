# Territorial Dominion

A multiplayer, turn-based territorial strategy game written in C, featuring a concurrent TCP server, socket multiplexing, a custom application-layer protocol and a modular game engine.

## Features

- TCP client-server architecture using POSIX sockets.
- Concurrent connection management through `select()`.
- Support for up to 10 connected clients and 4 simultaneous matches.
- User registration, authentication and persistent account storage.
- Automatic two-player matchmaking.
- Server-side command validation and game state management.
- TCP command buffering and reconstruction.
- Turn-based territorial conquest, combat and reinforcement.
- Player-specific board visibility.
- Real-time opponent notifications.
- Automatic match termination and connection cleanup.
- Interactive command-line interface.

## Architecture

The project follows a modular client-server architecture, separating network communication, protocol processing, user management and game logic.

```text
          Client A           Client B
              |                  |
              +------- TCP ------+
                       |
                TCP Server
                 select()
                       |
              Command Handler
                /          \
       User Management    Match Management
                                |
                           Game Board
                                |
                          Territory Cells
```

The server maintains the authoritative game state, validates incoming commands and applies game rules. Clients provide a command-line interface for interacting with the server.

## Project Structure

```text
territorial-dominion/
├── casilla/
│   ├── casilla.c
│   └── casilla.h
├── partida/
│   ├── partida.c
│   └── partida.h
├── tablero/
│   ├── tablero.c
│   └── tablero.h
├── servidor/
│   ├── cliente.c
│   ├── cliente.h
│   ├── comandos.c
│   ├── comandos.h
│   ├── servidor.c
│   ├── servidor.h
│   ├── usuario.c
│   └── usuario.h
├── Makefile
├── README.md
├── LICENSE
└── .gitignore
```

## Game Mechanics

Each match takes place on a 5 × 5 board containing 25 territories.

- Two players start in randomly selected, distinct territories with 30 units each.
- Players alternate turns to conquer neutral territories, attack enemy territories or reinforce their own positions.
- Actions are restricted to horizontally or vertically adjacent territories.
- Enemy unit counts are hidden from the opposing player.
- An attack succeeds when the attacking units outnumber the defending units.
- Territories without units become neutral.
- Invalid actions do not consume a turn.
- Matches end after 10 valid turns or when a player loses all their territories.

The winner is determined by the number of controlled territories. In case of a tie, the total number of units is used as a secondary criterion.

## Communication Protocol

The application implements a custom text-based protocol over TCP. Client commands are delimited by newline characters