# Pong Game

A classic Pong game implementation using Raylib in C++.

## Features

- **Classic Pong Gameplay**: Two paddles, one ball, endless fun
- **Single Player**: Play against AI-controlled paddle
- **Power-ups**: 
  - Green: Ball effects
  - Blue: Ball effects  
  - Orange: Ball becomes invisible/blinks
- **Visual Effects**:
  - Ball trail system
  - Smooth paddle movement
  - Power-up visual feedback
- **Audio**: Sound effects for paddle hits, wall bounces, and scoring

## Controls

- **W/S** or **Arrow Keys**: Move player paddle up/down
- AI automatically controls the opponent paddle

## Building

### Prerequisites
- GCC compiler
- Raylib library installed at `C:\raylib\`

### Compile and Run
```bash
build.bat
```

This will compile the game and create `build/main.exe`.

## Project Structure

```
Pong-Project/
├── include/
│   ├── config.h          # Game configuration and constants
│   ├── game_utils.h      # Utility functions
│   └── pong/
│       ├── Ball.h        # Ball class definition
│       ├── Paddle.h      # Player paddle class
│       └── CpuPaddle.h   # AI paddle class
├── src/
│   ├── main.cpp          # Entry point
│   ├── game_utils.cpp    # Utility implementations
│   └── pong/
│       ├── game_pong.cpp # Main game loop
│       ├── Ball.cpp      # Ball implementation
│       ├── paddle.cpp    # Player paddle implementation
│       └── cpuPaddle.cpp # AI paddle implementation
└── build.bat             # Build script
```

## Game Mechanics

- Ball bounces off walls and paddles
- Score increases when ball passes opponent's paddle
- Power-ups appear randomly and affect ball behavior
- AI difficulty adjusts to ball position

## Tutorial

This project was created following Programming With Nick's Raylib tutorial series:
- **YouTube Channel**: [Programming With Nick](https://www.youtube.com/@programmingwithnick)
- **Tutorial Series**: New to Raylib? Start here (https://www.youtube.com/watch?v=VLJlTaFvHo4&list=PLwR6ZGPvjVOTIMqUXnqyWaIfQg0xdHNZn&index=2)

## License

This project is open source. Feel free to modify and distribute.