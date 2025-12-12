#ifndef MAZE_H
#define MAZE_H

#include "raylib.h"
#include <vector>

struct Wall
{
    Rectangle bounds;
    Color color;
};

struct Intersection
{
    Vector2 position;
    float radius;
    Color color;
};

class Maze
{
private:
    std::vector<Wall> walls;
    std::vector<Intersection> intersections;
    
    // Maze dimensions
    int width, height;
    int cellSize;
    
    // Colors
    Color streetColor;
    Color sidewalkColor;
    Color intersectionColor;
    
public:
    Maze();
    ~Maze();
    
    void Initialize(int screenWidth, int screenHeight);
    void Render();
    
    // Collision detection
    bool CheckWallCollision(Rectangle bounds);
    bool IsValidPosition(Vector2 position, float radius);
    
    // Getters
    std::vector<Wall> GetWalls() const { return walls; }
    std::vector<Intersection> GetIntersections() const { return intersections; }
    
    // City street generation
    void GenerateCityStreets();
    void AddWall(int x, int y, int width, int height);
    void AddIntersection(int x, int y);
    
    // Helper functions
    Vector2 GetRandomValidPosition(float radius);
};

#endif // MAZE_H
