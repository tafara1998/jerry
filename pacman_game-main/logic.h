#pragma once

#ifdef _WIN32
//#include <Windows.h>
#else
//#include <unistd.h>
#endif

#include "globals.h"
#include "stdio.h"
#include "ai.h"

enum eDirection bufferDir;
bool getGhostCollision();
bool atePowerUp(int x, int y);
void onPacCollision();
void resetGame();

// --- Utility: collision checks ---
// Check whether a player-sized rectangle placed at (x,y) overlaps any wall tile.
bool getCollision(int x, int y)
{
    for (int i = 0; i < sizeOfWallArray; i++)
    {
        if ((wallsX[i] >= x && wallsX[i] < x + pacWideRight.width) &&
            (wallsY[i] >= y && wallsY[i] < y + pacWideRight.height))
        {
            return true;
        }
    }
    return false;
}

// Check whether Pac at (x,y) ate any visible food. If so, hide it and return true.
bool ateFood(int x, int y, int sizeOfFoodArray)
{
    for (int i = 0; i < sizeOfFoodArray; i++)
    {
        if ((foodsX[i] >= x && foodsX[i] < x + pacWideRight.width) &&
            (foodsY[i] >= y && foodsY[i] < y + pacWideRight.height) && showFood[i])
        {
            showFood[i] = false;
            return true;
        }
    }
    return false;
}

// Read and buffer player input, update `dir` when the buffered direction is clear.
void getInput()
{
    if (!allowUserInput)
        return;

    if (IsKeyPressed(KEY_P))
        paused = !paused;

    if (IsKeyPressed(KEY_R))
        resetGame();

    if (IsKeyPressed(KEY_L))
    {
        blinkyX = pacX;
        blinkyY = pacY;
    }

    if (IsKeyPressed(KEY_SPACE))
        playStartScene = true;

    // Read direction keys into the input buffer.
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        bufferDir = RIGHT;
    else if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        bufferDir = LEFT;
    else if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        bufferDir = UP;
    else if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        bufferDir = DOWN;

    // Only change the active direction when the immediate tiles ahead are free.
    if (bufferDir == RIGHT && !getCollision(pacX + 1, pacY) && !getCollision(pacX + 2, pacY) && !getCollision(pacX + 3, pacY))
        dir = RIGHT;
    else if (bufferDir == LEFT && !getCollision(pacX - 1, pacY) && !getCollision(pacX - 2, pacY) && !getCollision(pacX - 3, pacY))
        dir = LEFT;
    else if (bufferDir == UP && !getCollision(pacX, pacY - 1) && !getCollision(pacX, pacY - 2) && !getCollision(pacX, pacY - 3))
        dir = UP;
    else if (bufferDir == DOWN && !getCollision(pacX, pacY + 1) && !getCollision(pacX, pacY + 2) && !getCollision(pacX, pacY + 3))
        dir = DOWN;
}

// Main per-frame update: move player, handle collisions, power-ups, ghost interactions.
void updateLogic(int *x, int *y)
{
    if (startMenu)
        return;

    // Historical quirk: original code calls getInput twice to behave correctly.
    getInput();
    getInput();

    if (dead)
    {
        dir = STOP;
        return;
    }

    // Move player by fixed step.
    if (dir == LEFT)
        *x -= 3;
    else if (dir == RIGHT)
        *x += 3;
    else if (dir == UP)
        *y -= 3;
    else if (dir == DOWN)
        *y += 3;

    // If movement caused a collision, nudge the player out and stop movement.
    if (getCollision(*x, *y) && dir == LEFT)
    {
        while (getCollision(*x, *y))
            *x += 1;
        dir = STOP;
    }
    if (getCollision(*x, *y) && dir == RIGHT)
    {
        while (getCollision(*x, *y))
            *x -= 1;
        dir = STOP;
    }
    if (getCollision(*x, *y) && dir == UP)
    {
        while (getCollision(*x, *y))
            *y += 1;
        dir = STOP;
    }
    if (getCollision(*x, *y) && dir == DOWN)
    {
        while (getCollision(*x, *y))
            *y -= 1;
        dir = STOP;
    }

    // Horizontal wrap (teleport tunnel).
    if (pacX <= 7)
        pacX = 454;
    else if (pacX >= 454)
        pacX = 7;

    // Eat food and award score.
    if (ateFood(*x, *y, sizeOfFoodArray))
        score++;

    // Power-up handling.
    if (atePowerUp(pacX, pacY))
        poweredUp = true;

    if (poweredUp)
        poweredUpDuration++;

    // Update ghosts and check collisions.
    updateAi();
    getGhostCollision();

    // Handle ghost-eaten animation/timeout and point display.
    static const int powerEatMaxTime = 50;
    static int powerEatAnimCounter = 0;
    static const int pointsEarned = 200;

    if (blinkyDead || clydeDead || inkyDead || pinkyDead)
    {
        if (!showedPoints)
        {
            DrawText("200", pacX + 5, pacY + pacHeight / 2, 15, WHITE);
            updateAiMovement = false;
            allowUserInput = false;

            if (blinkyDead)
                showBlinky = false;
            else if (clydeDead)
                showClyde = false;
            else if (inkyDead)
                showInky = false;
            else if (pinkyDead)
                showPinky = false;

            powerEatAnimCounter++;
        }

        if (powerEatAnimCounter >= powerEatMaxTime)
        {
            if (!showBlinky)
                showBlinky = true;
            else if (!showClyde)
                showClyde = true;
            else if (!showInky)
                showInky = true;
            else if (!showPinky)
                showPinky = true;

            updateAiMovement = true;
            allowUserInput = true;
            drawPac = true;
            powerEatAnimCounter = 0;
            showedPoints = true;
        }
    }
}

// Check collisions between Pac and ghosts. Returns true if any collision occurred.
bool getGhostCollision()
{
    bool collidedAny = false;

    // When powered up we use rectangle hitboxes and allow Pac to eat ghosts.
    Rectangle pacHitBox = {pacX, pacY, pacWidth, pacHeight};
    Rectangle blinkyHitBox = {blinkyX, blinkyY, blinkyWidth * 0.5f, blinkyHeight * 0.5f};
    Rectangle clydeHitBox = {clydeX, clydeY, clydeWidth * 0.5f, clydeHeight * 0.5f};
    Rectangle inkyHitBox = {inkyX, inkyY, inkyWidth * 0.5f, inkyHeight * 0.5f};
    Rectangle pinkyHitBox = {pinkyX, pinkyY, pinkyWidth * 0.5f, pinkyHeight * 0.5f};

    if (CheckCollisionRecs(pacHitBox, blinkyHitBox) && poweredUp && !blinkyDead)
    {
        showBlinky = true;
        updateAiMovement = true;
        dir = STOP;
        bufferDir = STOP;
        drawPac = false;
        blinkyDead = true;
        showedPoints = false;
        score += 200;
        collidedAny = true;
    }
    if (CheckCollisionRecs(pacHitBox, clydeHitBox) && poweredUp && !clydeDead)
    {
        showClyde = true;
        updateAiMovement = true;
        dir = STOP;
        bufferDir = STOP;
        drawPac = false;
        clydeDead = true;
        showedPoints = false;
        score += 200;
        collidedAny = true;
    }
    if (CheckCollisionRecs(pacHitBox, inkyHitBox) && poweredUp && !inkyDead)
    {
        showInky = true;
        updateAiMovement = true;
        dir = STOP;
        bufferDir = STOP;
        drawPac = false;
        inkyDead = true;
        showedPoints = false;
        score += 200;
        collidedAny = true;
    }
    if (CheckCollisionRecs(pacHitBox, pinkyHitBox) && poweredUp && !pinkyDead)
    {
        showPinky = true;
        updateAiMovement = true;
        dir = STOP;
        bufferDir = STOP;
        drawPac = false;
        pinkyDead = true;
        showedPoints = false;
        score += 200;
        collidedAny = true;
    }

    // When not powered up use a simple distance-based check to detect player death.
    int distXBlinky = abs(pacX - blinkyX);
    int distYBlinky = abs(pacY - blinkyY);
    int distXClyde = abs(pacX - clydeX);
    int distYClyde = abs(pacY - clydeY);
    int distXInky = abs(pacX - inkyX);
    int distYInky = abs(pacY - inkyY);
    int distXPinky = abs(pacX - pinkyX);
    int distYPinky = abs(pacY - pinkyY);

    const int collisionDist = 25;

    if (distXBlinky < collisionDist && distYBlinky < collisionDist && !poweredUp)
    {
        collided = true;
        onPacCollision();
        collidedAny = true;
    }
    if (distXClyde < collisionDist && distYClyde < collisionDist && !poweredUp)
    {
        collided = true;
        onPacCollision();
        collidedAny = true;
    }
    if (distXInky < collisionDist && distYInky < collisionDist && !poweredUp)
    {
        collided = true;
        onPacCollision();
        collidedAny = true;
    }
    if (distXPinky < collisionDist && distYPinky < collisionDist && !poweredUp)
    {
        collided = true;
        onPacCollision();
        collidedAny = true;
    }

    return collidedAny;
}

// Check if Pac overlapped a visible power-up. If so, hide it and reset poweredUp timer.
bool atePowerUp(int pacX, int pacY)
{
    for (int i = 0; i < numPowerups; i++)
    {
        if (powerUpX[i] >= pacX && powerUpX[i] <= pacX + pacWideLeft.width &&
            powerUpY[i] >= pacY && powerUpY[i] <= pacY + pacWideLeft.height)
        {
            if (showPowerUp[i])
            {
                showPowerUp[i] = false;
                poweredUpDuration = 0;
                return true;
            }
        }
    }
    return false;
}

// Reset ghosts to their start positions and clear wall-crossing state.
void resetGhostPositions()
{
    blinkyX = ghostStartX[0];
    blinkyY = ghostStartY[0];
    blinkyCrossedWall = false;

    clydeX = ghostStartX[1];
    clydeY = ghostStartY[1];
    clydeCrossedWall = false;

    inkyX = ghostStartX[2];
    inkyY = ghostStartY[2];
    inkyCrossedWall = false;

    pinkyX = ghostStartX[3];
    pinkyY = ghostStartY[3];
    pinkyCrossedWall = false;
}

// Handle player death: stop movement and reduce lives.
void onPacCollision()
{
    dir = STOP;
    dead = true;
    lives--;
}

// Fully reset the game state to starting values.
void resetGame()
{
    for (int i = 0; i < sizeOfFoodArray; i++)
        showFood[i] = true;

    for (int i = 0; i < numPowerups; i++)
        showPowerUp[i] = true;

    resetGhostPositions();
    dead = false;
    deathFrameCounter = 0;
    blinkyWait = 100;
    clydeWait = 400;
    inkyWait = 800;
    pinkyWait = 1200;

    lives = 3;
    score = 0;
    pacX = 210;
    pacY = 265;
    dir = STOP;
    bufferDir = STOP;
}

