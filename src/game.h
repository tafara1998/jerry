#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "player.h"
#include "maze.h"
#include "traffic.h"
#include "ghost.h"
#include <vector>

class Game
{
private:
    // Game state
    bool isRunning;
    int score;
    int level;
    
    // Game objects
    Player player;
    Maze maze;
    TrafficSystem traffic;
    std::vector<Ghost> ghosts;
    
    // Game settings
    const int SCREEN_WIDTH = 1200;
    const int SCREEN_HEIGHT = 800;
    const int TARGET_FPS = 60;
    
    // Game timing
    float deltaTime;
    
public:
    Game();
    ~Game();
    
    bool Initialize();
    void Run();
    void Shutdown();
    
    void Update();
    void Render();
    
    void HandleInput();
    void UpdateGameLogic();
    void CheckCollisions();
};

#endif // GAME_H
