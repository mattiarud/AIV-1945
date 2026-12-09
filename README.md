# AIV 1945

AIV 1945 is a 2D vertical scrolling shoot 'em up developed in C using the Raylib library, as part of the third-year programming course at AIV.

## Game Description

The player controls an aircraft flying over the ocean, fighting enemy aircraft, avoiding enemy projectiles and collecting extra lives.

The objective is to survive as long as possible and achieve the highest score by destroying enemies.

### Features

- Vertical scrolling environment with randomly generated islands.
- Four different enemy aircraft.
- Animated aircraft and explosions.
- Player and enemy shooting.
- Collision detection.
- Energy, lives and score management.
- Player respawn with temporary invulnerability.
- Background music and sound effects.
- Object pooling using AIV Collections.
- Main menu and Game Over screen.
- Extra life collectibles.

## User Guide

### Controls

| Key | Action |
|---|---|
| WASD / Arrow Keys | Move aircraft |
| Space | Shoot |
| W/S or Up/Down | Navigate menu |
| Enter | Confirm selection / Return to menu |
| Esc | Exit game |

### Gameplay

The player starts with 3 lives and 100 energy points.

- Enemy projectiles deal 20 damage.
- Collisions with enemy aircraft deal 40 damage.
- Destroying an enemy awards 100 points.
- Losing all energy removes one life.
- After losing a life, the player respawns with full energy and cannot move or take damage for 3 seconds.
- Extra life collectibles appear every 20 seconds.
- The player can have a maximum of 5 lives.

The game ends when all lives are lost.

## Developer Guide

### Technologies

- C11
- Raylib 6.2
- CMake 4.0 or newer
- Microsoft Visual Studio 2022 / MSVC
- AIV Collections
- Clove Unit 2.4.6

### Project Structure

| Directory | Description |
|---|---|
| `src/` | Game source files |
| `include/` | Headers and configuration |
| `assets/` | Graphics and audio resources |
| `aiv-collections/` | Dynamic vector implementation |
| `tests/` | Unit testing framework and test suites |

### Build Instructions

Install Raylib 6.2, CMake and the Microsoft C/C++ compiler.

Configure the project from the root directory, replacing the Raylib path with your installation directory:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DRAYLIB_PATH="C:/path/to/raylib"
```

Compile the project:

```powershell
cmake --build build --config Release
```

Run the game:

```powershell
.\build\Release\AIV_1945.exe
```

The assets directory is automatically copied to the executable directory during compilation.

### Unit Testing

The project uses Clove Unit to test the dynamic vector, bullet pool and player logic.

Run the tests using:

```powershell
ctest --test-dir build -C Release --verbose
```

The latest verified Debug test run contains 18 successful tests:

| Test Suite | Tests |
|---|---:|
| VectorSuite | 7 |
| BulletSuite | 6 |
| PlayerSuite | 5 |
| Total | 18 |

### Architecture

The project is divided into independent modules responsible for player management, enemies, bullets, collisions, explosions, level rendering, user interface, audio, menu and perks.

Dynamic vectors are used to implement reusable object pools. Game resources are initialized before use and released when they are no longer required.

## Credits

Educational project developed for the AIV third-year programming course.

- Framework: Raylib
- Unit testing: Clove Unit
- Collections: AIV Collections
- Graphics and audio: provided course assets