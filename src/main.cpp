#include "raylib.h"
#include "game.h"

int main(void)
{
    // Initialize the game
    Game game;
    
    if (!game.Initialize())
    {
        return -1;
    }
    
    // Main game loop
    game.Run();
    
    // Cleanup
    game.Shutdown();
    
    return 0;
}
