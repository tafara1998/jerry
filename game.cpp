#include "game.h"
#include <iostream>

Game::Game()
{
    isRunning = false;
    score = 0;
    level = 1;
    deltaTime = 0.0f;
}

Game::~Game()
{
    Shutdown();
}

bool Game::Initialize()
{
    // Initialize Raylib
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Congested Pac-Man");
    SetTargetFPS(TARGET_FPS);
    
    if (!IsWindowReady())
    {
        std::cerr << "Failed to initialize window!" << std::endl;
        return false;
    }
    
    // Initialize game objects
    player.Initialize({SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f});
    maze.Initialize(SCREEN_WIDTH, SCREEN_HEIGHT);
    traffic.Initialize(SCREEN_WIDTH, SCREEN_HEIGHT);
    
    // Initialize ghosts
    ghosts.clear();
    ghosts.push_back(Ghost());
    ghosts.push_back(Ghost());
    ghosts.push_back(Ghost());
    ghosts.push_back(Ghost());
    
    ghosts[0].Initialize({100, 100}, RED);      // Blinky
    ghosts[1].Initialize({SCREEN_WIDTH - 100, 100}, PINK);  // Pinky
    ghosts[2].Initialize({100, SCREEN_HEIGHT - 100}, CYAN); // Inky
    ghosts[3].Initialize({SCREEN_WIDTH - 100, SCREEN_HEIGHT - 100}, ORANGE); // Clyde
    
    isRunning = true;
    
    std::cout << "Congested Pac-Man initialized successfully!" << std::endl;
    return true;
}

void Game::Run()
{
    while (isRunning && !WindowShouldClose())
    {
        deltaTime = GetFrameTime();
        
        Update();
        Render();
    }
}

void Game::Shutdown()
{
    if (IsWindowReady())
    {
        CloseWindow();
    }
    isRunning = false;
}

void Game::Update()
{
    HandleInput();
    UpdateGameLogic();
    CheckCollisions();
}

void Game::Render()
{
    BeginDrawing();
    
    ClearBackground(BLACK);
    
    // Render game objects
    maze.Render();
    traffic.Render();
    
    // Render ghosts
    for (auto& ghost : ghosts)
    {
        ghost.Render();
    }
    
    player.Render();
    
    // Render UI
    DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);
    DrawText(TextFormat("Level: %d", level), 10, 35, 20, WHITE);
    
    if (traffic.IsRushHour())
    {
        DrawText("RUSH HOUR!", SCREEN_WIDTH - 150, 10, 20, RED);
    }
    
    DrawFPS(SCREEN_WIDTH - 100, SCREEN_HEIGHT - 30);
    
    EndDrawing();
}

void Game::HandleInput()
{
    // Handle player input
    player.HandleInput();
    
    // Check for game controls
    if (IsKeyPressed(KEY_R))
    {
        // Restart game
        score = 0;
        level = 1;
        player.Initialize({SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f});
    }
    
    if (IsKeyPressed(KEY_ESCAPE))
    {
        isRunning = false;
    }
}

void Game::UpdateGameLogic()
{
    // Update game objects
    player.Update(deltaTime);
    traffic.Update(deltaTime);
    
    // Update ghosts
    for (auto& ghost : ghosts)
    {
        ghost.Update(deltaTime, player.GetPosition());
    }
    
    // Keep player within screen bounds
    Vector2 pos = player.GetPosition();
    if (pos.x < 20) pos.x = 20;
    if (pos.x > SCREEN_WIDTH - 20) pos.x = SCREEN_WIDTH - 20;
    if (pos.y < 20) pos.y = 20;
    if (pos.y > SCREEN_HEIGHT - 20) pos.y = SCREEN_HEIGHT - 20;
    player.SetPosition(pos);
    
    // Update score based on movement (encourage exploration)
    static float scoreTimer = 0.0f;
    scoreTimer += deltaTime;
    if (scoreTimer >= 1.0f) // Add score every second
    {
        score += 10;
        scoreTimer = 0.0f;
    }
}

void Game::CheckCollisions()
{
    // Check collision with traffic
    if (traffic.CheckVehicleCollision(player.GetBounds()))
    {
        // Player hit by vehicle - game over or lose points
        score = std::max(0, score - 100);
        
        // Reset player position
        player.SetPosition({SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f});
    }
    
    // Check collision with ghosts
    for (const auto& ghost : ghosts)
    {
        if (CheckCollisionRecs(player.GetBounds(), ghost.GetBounds()))
        {
            if (ghost.GetState() == FRIGHTENED)
            {
                // Ghost is frightened - player gets points
                score += 200;
            }
            else
            {
                // Player caught by ghost - lose points and reset
                score = std::max(0, score - 50);
                player.SetPosition({SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f});
            }
        }
    }
    
    // Check for level completion (survive for a certain time)
    static float levelTimer = 0.0f;
    levelTimer += deltaTime;
    if (levelTimer >= 60.0f) // 60 seconds per level
    {
        level++;
        levelTimer = 0.0f;
        score += 500; // Bonus for completing level
        
        // Increase traffic density for next level
        traffic.SetTrafficDensity(1.0f + (level * 0.2f));
    }
}
