# Snake

A Snake game written in C with SDL3 that can be played manually or controlled by a pathfinding AI. The AI uses a breadth-first search (BFS) to find a route to the fruit, then chooses from the remaining open tiles when no route is available.

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![SDL3](https://img.shields.io/badge/SDL3-182D43?style=for-the-badge)

## Features

- Classic Snake gameplay on a 30 x 20 tile board
- Manual keyboard controls
- Automatic mode that calculates paths to the fruit
- Collision detection for walls and the snake's body
- Random fruit placement that avoids occupied tiles
- Automatic reset after a collision
- Snake growth after collecting fruit
- Fallback move selection that considers reachable open area

## Controls

| Action | Keys |
| --- | --- |
| Move up | `W` or Up Arrow |
| Move down | `S` or Down Arrow |
| Move left | `A` or Left Arrow |
| Move right | `D` or Right Arrow |
| Quit | Close the window |

Opposite directions cannot be selected, preventing an immediate 180-degree turn.

## How It Works

The game board is represented as a grid of 50-pixel tiles. The snake is an array of grid coordinates, with the first element representing the head.

The AI uses BFS to search from the snake's head for the shortest available route to the fruit. Breadth-first search is useful here because every move costs one tile; the first fruit position it reaches is therefore one of the shortest paths. If it cannot reach the fruit, the program evaluates safe adjacent tiles and selects the move that opens the largest reachable area.

The game uses SDL3 for window creation, rendering, keyboard input, timing, and the event loop.

## Requirements

- macOS
- [Homebrew](https://brew.sh/) for installing SDL3
- A C compiler such as Clang

## Build and Run

Install SDL3 with Homebrew:

```bash
brew install sdl3
```

Build the executable from the project directory:

```bash
make
```

Run the game:

```bash
./main
```

The included Makefile compiles `main.c` with Clang and links it against SDL3.

## Changing Between AI and Manual Play

The game starts in automatic mode. At the top of `main`, change:

```c
bool isAutomatic = true;
```

to:

```c
bool isAutomatic = false;
```

to play manually. Set it back to `true` to re-enable the AI.

## Project Structure

```text
main.c    Main game loop, graphics, controls, collisions, and BFS AI
Makefile  Build instructions for Clang and SDL3
main      Compiled executable
```

## What I Learned

This project helped me practice C programming, data structures, and algorithmic problem-solving. I gained experience with arrays and structs, functions and control flow, collision detection, randomized events, and debugging a continuous game loop. Implementing the AI also gave me hands-on experience with graph traversal, breadth-first search, backtracking, and choosing a fallback strategy when no path to the goal is available.

## Why This Project Was Built

Snake is an approachable project for learning game development, but the AI version also demonstrates that the project goes beyond a basic implementation. The same code that draws and updates the game also models the board, searches for valid moves, and adjusts the player's strategy after an obstacle or collision.
