#ifndef GHOST_H
#define GHOST_H

#include "raylib.h"
#include <vector>

enum GhostState
{
    CHASE,
    SCATTER,
    FRIGHTENED
};

class Ghost
{
private:
    Vector2 position;
    Vector2 velocity;
    Vector2 targetPosition;
    Color color;
    float speed;
    float radius;
    GhostState state;
    
    // AI behavior
    float stateTimer;
    float chaseTime;
    float scatterTime;
    float frightenedTime;
    
    // Movement
    Vector2 lastDirection;
    std::vector<Vector2> possibleDirections;
    
public:
    Ghost();
    ~Ghost();
    
    void Initialize(Vector2 startPos, Color ghostColor);
    void Update(float deltaTime, Vector2 playerPos);
    void Render();
    
    // AI
    void UpdateAI(Vector2 playerPos);
    void SetTarget(Vector2 target);
    Vector2 ChooseDirection();
    
    // State management
    void SetState(GhostState newState);
    void UpdateState(float deltaTime);
    
    // Getters
    Vector2 GetPosition() const { return position; }
    float GetRadius() const { return radius; }
    Rectangle GetBounds() const;
    GhostState GetState() const { return state; }
    
    // Setters
    void SetPosition(Vector2 newPos) { position = newPos; }
    void SetSpeed(float newSpeed) { speed = newSpeed; }
};

#endif // GHOST_H
