#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

class Player
{
private:
    Vector2 position;
    Vector2 velocity;
    float speed;
    float radius;
    Color color;
    
    // Movement state
    bool canMoveUp, canMoveDown, canMoveLeft, canMoveRight;
    
    // Animation
    float mouthAngle;
    float mouthSpeed;
    bool mouthOpening;
    
public:
    Player();
    ~Player();
    
    void Initialize(Vector2 startPos);
    void Update(float deltaTime);
    void Render();
    
    // Movement
    void HandleInput();
    void Move(float deltaTime);
    void SetCanMove(bool up, bool down, bool left, bool right);
    
    // Getters
    Vector2 GetPosition() const { return position; }
    float GetRadius() const { return radius; }
    Rectangle GetBounds() const;
    
    // Setters
    void SetPosition(Vector2 newPos) { position = newPos; }
    void SetSpeed(float newSpeed) { speed = newSpeed; }
    
    // Animation
    void UpdateAnimation(float deltaTime);
    void DrawPacMan();
};

#endif // PLAYER_H
