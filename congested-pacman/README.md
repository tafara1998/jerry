# 🚦 Congested Pac-Man

A modern twist on the classic Pac-Man game set in a busy city environment with dynamic traffic and congestion mechanics.

## 🎮 Game Features

### Core Gameplay
- **Urban Pac-Man**: Navigate through city streets instead of traditional mazes
- **Dynamic Traffic**: Cars, trucks, buses, and motorcycles moving through the city
- **Rush Hour Events**: Periodic traffic surges that increase difficulty
- **Collision System**: Avoid getting hit by vehicles
- **Progressive Difficulty**: Traffic density increases with each level

### Traffic System
- **Multiple Vehicle Types**: Different sizes, speeds, and behaviors
- **Realistic Movement**: Vehicles follow traffic patterns and spawn from edges
- **Rush Hour Mode**: Intense traffic periods with increased vehicle spawn rates
- **Dynamic Spawning**: Vehicles continuously enter and exit the city

### Visual Design
- **City Street Layout**: Grid-based urban environment
- **Intersections**: Traffic control points throughout the city
- **Building Blocks**: Obstacles that create realistic city navigation
- **Animated Pac-Man**: Classic mouth animation with modern graphics

## 🎯 Controls

- **Arrow Keys**: Move Pac-Man in four directions
- **R**: Restart the game
- **ESC**: Exit the game

## 🏗️ Building the Game

### Prerequisites
- MSYS2 with MinGW-w64
- Git (for submodules)

### Setup
1. Clone the repository
2. Initialize Raylib submodule:
   ```bash
   make setup
   ```
3. Build the game:
   ```bash
   make
   ```
4. Run the game:
   ```bash
   make run
   ```

### Manual Build
```bash
# Build Raylib
make -C lib/raylib/src PLATFORM=PLATFORM_DESKTOP

# Compile the game
g++ -Wall -Wextra -g -std=c++17 -Ilib/raylib/src -c src/*.cpp -o obj/*.o

# Link the executable
g++ -o bin/congested-pacman obj/*.o -Llib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
```

## 🎮 How to Play

1. **Navigate**: Use arrow keys to move Pac-Man through the city streets
2. **Avoid Traffic**: Don't get hit by vehicles - you'll lose points and reset position
3. **Survive Rush Hour**: During rush hour events, traffic becomes much more intense
4. **Score Points**: Earn points by surviving and exploring the city
5. **Level Up**: Complete levels by surviving for 60 seconds each

## 🚀 Future Features

- **Power-ups**: Traffic light control, speed boost, invisibility
- **Multiple Levels**: Different city districts with unique layouts
- **Sound Effects**: Car horns, traffic sounds, background music
- **High Score System**: Save and display best scores
- **Multiplayer**: Compete with friends in the same city

## 🛠️ Technical Details

- **Engine**: Raylib (C graphics library)
- **Language**: C++17
- **Architecture**: Object-oriented design with separate classes for game systems
- **Platform**: Windows (MinGW-w64)

## 📁 Project Structure

```
congested-pacman/
├── src/                    # Source code
│   ├── main.cpp           # Entry point
│   ├── game.h/cpp         # Main game class
│   ├── player.h/cpp       # Pac-Man player
│   ├── maze.h/cpp         # City street layout
│   └── traffic.h/cpp      # Traffic system
├── assets/                # Game assets
│   ├── sprites/           # Graphics
│   ├── sounds/            # Audio
│   └── maps/              # Level data
├── lib/                   # Dependencies
│   └── raylib/            # Raylib library
└── Makefile              # Build configuration
```

## 🎨 Game Design Philosophy

Congested Pac-Man reimagines the classic arcade game for the modern urban experience. Instead of navigating through a maze to collect dots, players must navigate through busy city streets while avoiding traffic. The game captures the stress and excitement of urban navigation while maintaining the core Pac-Man gameplay loop.

The traffic system creates dynamic, unpredictable challenges that keep the game fresh and engaging. Rush hour events add strategic depth, requiring players to adapt their movement patterns to survive intense traffic periods.

---

**Enjoy navigating the congested city streets!** 🚗💨
