# Reversi: C++ Terminal Game

A complete Reversi (Othello) game that runs in the terminal, written in modern C++ (C++17) with an object-oriented design. You can play against a computer opponent at three difficulty levels, or against another person on the same keyboard.

The board is drawn as a coloured block grid using ANSI colours and Unicode characters. There is also a plain-ASCII mode for older consoles.

## Features

- **Two game modes:** player vs bot, and player vs player.
- **Bot with three difficulty levels.** Hard searches 6 moves ahead and plays the endgame perfectly.
- **Full rule enforcement:** move validation in all 8 directions, disc flipping, automatic passing and game-over detection.
- **Readable board:** legal moves are marked with dots, the last move is highlighted, and scores update live.
- **Forgiving input:** `D3`, `d3` and `3d` are all accepted, and there are `moves` and `quit` commands.
- **Cross-platform:** runs on Windows, macOS and Linux. Build configurations are included for VS Code, Make and CMake.

## Quick Start

Requirements: a C++17 compiler (g++ / MinGW-w64 / clang).

```bash
# Make
make run

# or CMake
cmake -B build && cmake --build build
./build/reversi

# or g++ directly
g++ -std=c++17 -O2 -Iinclude src/*.cpp -o bin/reversi
./bin/reversi
```

**VS Code:** open the folder, press `Ctrl+Shift+B` to build, then run `./bin/reversi` (`.\bin\reversi.exe` on Windows) in the terminal. Press `F5` to debug.

## Architecture

The code keeps each concern in its own class: the rules, the players, the display and the game flow.

```
include/            src/
├── Board.h         ├── Board.cpp         Game rules & state
├── Player.h        ├── HumanPlayer.cpp   Keyboard input
│                   ├── AIPlayer.cpp      Minimax bot
├── Renderer.h      ├── Renderer.cpp      Terminal drawing
├── Game.h          ├── Game.cpp          Turn loop
                    └── main.cpp          Menus & setup
```

| Class | Responsibility |
|---|---|
| `Board` | Owns the 8×8 grid and enforces every rule. It is the only code that can change the board. |
| `Player` | Abstract base class that exposes `chooseMove(const Board&)`. |
| `HumanPlayer` | Reads and validates moves typed by a person. |
| `AIPlayer` | Chooses moves using search and a position evaluation. |
| `Renderer` | Draws the board. Supports colour and ASCII modes. |
| `Game` | Alternates turns, handles passes and reports the result. |

`Game` only talks to players through the `Player` interface, so the same loop runs every game mode. Adding a new kind of player, such as a network opponent, only needs one new subclass.

**OOP principles used:**
- **Encapsulation:** the grid is private.
- **Abstraction and inheritance:** the `Player` hierarchy.
- **Polymorphism:** `Game` calls players through virtual `chooseMove`.
- **Single responsibility:** each class has one job.

## How Move Validation Works

From the target square, `Board` walks outward in each of the 8 compass directions. A direction is valid if it crosses one or more opponent discs and then reaches one of the current player's discs. A move is legal if at least one direction is valid. Applying the move flips every disc in each valid direction.

## The AI

The bot uses **negamax search with alpha-beta pruning**. Moves are ordered best-first so more of the search can be skipped.

Mid-game positions are scored with three factors:
- **Square values:** corners are highly valuable, and squares next to an empty corner are penalised. That penalty is dropped once the corner is taken.
- **Mobility:** how many legal moves each side has.
- **Disc count:** used only late in the game.

Near the end of the game, the bot searches all the way to the final position and plays perfectly.

| Level | Search depth | Plays perfectly from |
|---|---|---|
| Easy | 1 move (plus some random moves) | — |
| Medium | 3 moves | 8 empty squares |
| Hard | 6 moves | 12 empty squares |


## Possible Extensions

- Undo / redo using a move-history stack
- Save and load games
