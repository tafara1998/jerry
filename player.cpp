#include "player.h"
#include <cmath>

Player::Player()
{
    position = {0, 0};
    velocity = {0, 0};
    speed = 200.0f;
    radius = 20.0f;
    color = YELLOW;
    
    canMoveUp = canMoveDown = canMoveLeft = canMoveRight = true;
    
    mouthAngle = 0.0f;
    mouthSpeed = 5.0f;
    mouthOpening = true;
}

Player::~Player()
{
    // Cleanup if needed
}

void Player::Initialize(Vector2 startPos)
{
    position = startPos;
    velocity = {0, 0};
}

void Player::Update(float deltaTime)
{
    HandleInput();
    Move(deltaTime);
    UpdateAnimation(deltaTime);
}

void Player::Render()
{
    DrawPacMan();
}

void Player::HandleInput()
{
    velocity = {0, 0};
    
    if (IsKeyDown(KEY_UP))
        velocity.y = -1;
    if (IsKeyDown(KEY_DOWN))
        velocity.y = 1;
    if (IsKeyDown(KEY_LEFT))
        velocity.x = -1;
    if (IsKeyDown(KEY_RIGHT))
        velocity.x = 1;
    
    // Normalize diagonal movement
    if (velocity.x != 0 && velocity.y != 0)
    {
        velocity.x *= 0.707f; // 1/sqrt(2)
        velocity.y *= 0.707f;
    }
}

void Player::Move(float deltaTime)
{
    position.x += velocity.x * speed * deltaTime;
    position.y += velocity.y * speed * deltaTime;
}

void Player::SetCanMove(bool up, bool down, bool left, bool right)
{
    canMoveUp = up;
    canMoveDown = down;
    canMoveLeft = left;
    canMoveRight = right;
}

Rectangle Player::GetBounds() const
{
    return {position.x - radius, position.y - radius, radius * 2, radius * 2};
}

void Player::UpdateAnimation(float deltaTime)
{
    if (mouthOpening)
    {
        mouthAngle += mouthSpeed * deltaTime;
        if (mouthAngle >= 45.0f)
            mouthOpening = false;
    }
    else
    {
        mouthAngle -= mouthSpeed * deltaTime;
        if (mouthAngle <= 0.0f)
            mouthOpening = true;
    }
}

void Player::DrawPacMan()
{
    // Draw Pac-Man with animated mouth
    float startAngle = mouthAngle;
    float endAngle = 360.0f - mouthAngle;
    
    DrawCircleSector(position, radius, startAngle, endAngle, 0, color);
}
