#include "ghost.h"
#include <cmath>
#include <algorithm>

Ghost::Ghost()
{
    position = {0, 0};
    velocity = {0, 0};
    targetPosition = {0, 0};
    color = RED;
    speed = 100.0f;
    radius = 18.0f;
    state = CHASE;
    
    stateTimer = 0.0f;
    chaseTime = 20.0f;
    scatterTime = 7.0f;
    frightenedTime = 10.0f;
    
    lastDirection = {1, 0};
    
    // Initialize possible directions
    possibleDirections = {
        {1, 0},   // Right
        {-1, 0},  // Left
        {0, 1},   // Down
        {0, -1}   // Up
    };
}

Ghost::~Ghost()
{
    // Cleanup if needed
}

void Ghost::Initialize(Vector2 startPos, Color ghostColor)
{
    position = startPos;
    color = ghostColor;
    velocity = {0, 0};
    state = CHASE;
    stateTimer = 0.0f;
}

void Ghost::Update(float deltaTime, Vector2 playerPos)
{
    UpdateState(deltaTime);
    UpdateAI(playerPos);
    
    // Move the ghost
    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;
}

void Ghost::Render()
{
    // Draw ghost body
    DrawCircleV(position, radius, color);
    
    // Draw ghost eyes
    DrawCircle(position.x - 6, position.y - 6, 3, WHITE);
    DrawCircle(position.x + 6, position.y - 6, 3, WHITE);
    DrawCircle(position.x - 6, position.y - 6, 2, BLACK);
    DrawCircle(position.x + 6, position.y - 6, 2, BLACK);
    
    // Draw ghost bottom (wavy)
    for (int i = 0; i < 8; i++)
    {
        float x = position.x - radius + (i * radius * 2 / 7);
        float y = position.y + radius - 5;
        DrawCircle(x, y, 3, color);
    }
    
    // Draw state indicator
    if (state == FRIGHTENED)
    {
        DrawCircleV(position, radius + 5, BLUE);
    }
}

void Ghost::UpdateAI(Vector2 playerPos)
{
    switch (state)
    {
        case CHASE:
            SetTarget(playerPos);
            break;
        case SCATTER:
            // Move to corners
            SetTarget({100, 100});
            break;
        case FRIGHTENED:
            // Random movement
            SetTarget({position.x + (rand() % 200 - 100), position.y + (rand() % 200 - 100)});
            break;
    }
    
    // Choose direction towards target
    Vector2 direction = ChooseDirection();
    velocity.x = direction.x * speed;
    velocity.y = direction.y * speed;
}

void Ghost::SetTarget(Vector2 target)
{
    targetPosition = target;
}

Vector2 Ghost::ChooseDirection()
{
    Vector2 bestDirection = lastDirection;
    float bestDistance = 999999.0f;
    
    for (const auto& dir : possibleDirections)
    {
        // Don't reverse direction unless necessary
        if (dir.x == -lastDirection.x && dir.y == -lastDirection.y)
            continue;
            
        Vector2 newPos = {position.x + dir.x * 20, position.y + dir.y * 20};
        float distance = sqrt(pow(newPos.x - targetPosition.x, 2) + pow(newPos.y - targetPosition.y, 2));
        
        if (distance < bestDistance)
        {
            bestDistance = distance;
            bestDirection = dir;
        }
    }
    
    lastDirection = bestDirection;
    return bestDirection;
}

void Ghost::SetState(GhostState newState)
{
    state = newState;
    stateTimer = 0.0f;
    
    // Change speed based on state
    switch (state)
    {
        case CHASE:
            speed = 100.0f;
            break;
        case SCATTER:
            speed = 80.0f;
            break;
        case FRIGHTENED:
            speed = 50.0f;
            break;
    }
}

void Ghost::UpdateState(float deltaTime)
{
    stateTimer += deltaTime;
    
    switch (state)
    {
        case CHASE:
            if (stateTimer >= chaseTime)
            {
                SetState(SCATTER);
            }
            break;
        case SCATTER:
            if (stateTimer >= scatterTime)
            {
                SetState(CHASE);
            }
            break;
        case FRIGHTENED:
            if (stateTimer >= frightenedTime)
            {
                SetState(CHASE);
            }
            break;
    }
}

Rectangle Ghost::GetBounds() const
{
    return {position.x - radius, position.y - radius, radius * 2, radius * 2};
}
