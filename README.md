# BattleZone

A classic tank combat game inspired by the 1980 arcade game, built with C++, SDL2, and OpenGL.

## Features

- **Wireframe 3D Graphics**: Classic vector-style rendering using OpenGL
- **First-Person Tank Combat**: Control your tank from a first-person perspective
- **AI Enemy Tanks**: 5 enemy tanks with intelligent patrol, chase, and attack behaviors
- **Progressive Difficulty**: Enemies start slow and inaccurate, becoming faster and more accurate over 60 seconds
- **Projectile Combat**: Fire at enemies while dodging their return fire
- **Arena with Obstacles**: Navigate around randomly generated obstacles and arena boundaries
- **Collision Detection**: AABB-based collision system for tanks, projectiles, and obstacles
- **Scoring System**: Earn 100 points for each enemy destroyed

## Controls

- **W/Up Arrow**: Move forward
- **S/Down Arrow**: Move backward
- **A/Left Arrow**: Rotate left
- **D/Right Arrow**: Rotate right
- **SPACE**: Fire
- **M**: Toggle mouse capture
- **ESC**: Exit

## Difficulty Progression

Enemies progressively improve over 60 seconds:

| Time    | Speed         | Detection Range | Aim Accuracy    |
|---------|---------------|-----------------|-----------------|
| Start   | 1.5 units/sec | 10 units        | ±30° spread     |
| 60 sec  | 3.0 units/sec | 20 units        | Perfect aim     |

## Building

### Requirements

- CMake 3.16+
- C++20 compiler
- SDL2
- OpenGL

### Ubuntu/Debian

```bash
sudo apt-get install cmake libsdl2-dev libgl1-mesa-dev
```

### Build Instructions

```bash
mkdir build
cd build
cmake ..
make
```

### Run the Game

```bash
./BattleZone
```

### Run Tests

```bash
ctest
```

## Project Structure

```
BattleZone/
├── src/
│   ├── core/           # Window, Input, Camera
│   ├── math/           # Vector3, Matrix4
│   ├── renderer/       # OpenGL renderer
│   ├── game/           # Game logic (Player, Enemy, Level, etc.)
│   └── physics/        # Collision detection
├── tests/
│   └── integration/    # Integration tests
├── main.cpp            # Entry point
└── MILESTONES.md       # Development milestones
```

## Development Milestones

- ✅ **Milestone 1**: Basic Wireframe Rendering
- ✅ **Milestone 2**: 3D Rendering with Perspective Projection
- ✅ **Milestone 3**: Camera and Player Movement
- ✅ **Milestone 4**: Terrain and Obstacles
- ✅ **Milestone 5**: Enemy Tanks and AI
- ✅ **Milestone 6**: Shooting Mechanics

## License

This project is open source and available for educational purposes.

