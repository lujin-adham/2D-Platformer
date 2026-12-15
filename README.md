# 2D Platformer Game

A 2D side-scrolling platformer written in **C++17** with **SFML 3**. Run and jump across a 4000-pixel-wide level, collect coins, and avoid patrolling enemies. Built as an Object-Oriented Programming course project.

## Demo


https://github.com/user-attachments/assets/798193e0-2e3e-4e18-8c3d-d82be977262d



## Features

- Player movement with gravity, jumping, and an animated sprite (idle / run / jump)
- Tile-based platforms built from a 16 px grass tileset (scaled 2x)
- Five-layer parallax background
- AABB collision detection and resolution (minimum overlap)
- Patrolling enemies: touching one costs 10 health, with a 1-second invincibility window
- Coins worth 10 points (20 for bonus coins)
- Camera that follows the player and stays inside the level
- Main menu, pause menu, and game-over screen with mouse-hover buttons
- Health bar and score HUD

## Controls

| Key | Action |
| --- | --- |
| A / Left Arrow | Move left |
| D / Right Arrow | Move right |
| W / Up Arrow / Space | Jump |
| Esc | Pause / resume |
| R | Restart (when paused or game over) |
| M | Return to main menu (when paused or game over) |
| Enter | Restart after game over |

## OOP Design

| Class | Responsibility |
| --- | --- |
| `Entity` | Abstract base class with pure virtual `update()` and `draw()` |
| `Player`, `Enemy`, `Collectible` | Inherit from `Entity` (polymorphism) |
| `Platform` | A single tile-based platform |
| `Level` | Owns platforms, backgrounds, enemies and coins; resolves collisions |
| `Collision` | Static utility functions for collision checks and effects |
| `Score` | Tracks points |
| `UI` | Menus, buttons and HUD; returns a `UIAction` when a button is clicked |
| `Game` | Main loop, game states, camera; coordinates everything |

Game loop each frame: **events → update (using delta time) → draw**.

## Build & Run

Requirements: a C++17 compiler (g++), and [SFML 3.1.0](https://www.sfml-dev.org/). On Windows we used MSYS2 UCRT64:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
```

Compile (run from the project root so the `assets/` folder is found):

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o Platformer -lsfml-graphics -lsfml-window -lsfml-system
./Platformer
```

> The game loads files from `assets/` using relative paths, so always run it from the project root.

## Team

- Samaa Elwakeel
- Aisha Hany
- Lujin Adham
- Lama Mokhtar

## Credits

- Tileset and background art: **Grassland** by Shackhal (CC0)
- Font: Orbitron Bold
