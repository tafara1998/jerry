#include <raylib.h>
#include "mapGenerator.h"
#include "audio.h"
#include "logic.h"
#include "draw.h"
#include "ai.h"
#include "save.h"

#define SCALE 1.0f
#define HUD_EXTENSION_LENGTH 35*SCALE
void gameLoop();

int main()
{
    // Allow the window to be resized by the user
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    // Init basics
    float volume = 0.0f;
    InitWindow(windowWidth, windowHeight, "Pacman");
    SetTargetFPS(50);

    // Load assets and map
    loadTextures();
    sizeOfWallArray = loadMap();

    // Resize the window to match the map + HUD area
    SetWindowSize(map.width * SCALE, map.height * SCALE + HUD_EXTENSION_LENGTH);

    // Initial pacman placement for the start scene
    pacX = 0;
    pacY = windowHeight / 2;

    // Start audio system and set initial controls
    playAudio(volume);
    dir = STOP;
    bufferDir = STOP;

    // Initialize AI and load saved high score
    initAi();
    getHighScoreFromFile(&highScore);

    // Enter main game loop (no parameter required)
    gameLoop();

    return 0;
}

void gameLoop()
{
    // Create render targets: we render the game world offscreen and then draw it scaled
    RenderTexture2D target = LoadRenderTexture(windowWidth, windowHeight + HUD_EXTENSION_LENGTH);
    RenderTexture2D targetFlipped = LoadRenderTexture(windowWidth, windowHeight + HUD_EXTENSION_LENGTH);

    // Main loop: runs until the window is closed
    while (!WindowShouldClose())
    {
        frame++;

        // Keep music streams updated
        UpdateMusicStream(siren1);
        UpdateMusicStream(siren2);

        // Read inputs (buffering happens inside)
        getInput();

        // Begin rendering to the offscreen texture
        BeginTextureMode(target);
            BeginDrawing();
                ClearBackground(BLACK);

                // Update game logic (skipped when paused)
                if (!paused)
                    updateLogic(&pacX, &pacY);

                // Draw the entire scene
                draw(pacX, pacY);

                // Debug: show FPS
                DrawFPS(20, 20);
            EndDrawing();
        EndTextureMode();

        // Copy the rendered texture into a second render target (keeps existing behaviour)
        Vector2 position = {0};
        BeginTextureMode(targetFlipped);
            DrawTexture(target.texture, 0, 0, WHITE);
        EndTextureMode();

        // Draw the final texture to screen with scaling
        DrawTextureEx(targetFlipped.texture, position, 0, SCALE, WHITE);
    }

    // Save score and cleanup audio when exiting
    saveScoreToFile(score, highScore);
    CloseAudioDevice();
}