#include "maze.h"
#include <random>
#include <algorithm>

Maze::Maze()
{
    width = 0;
    height = 0;
    cellSize = 40;
    
    streetColor = DARKGRAY;
    sidewalkColor = GRAY;
    intersectionColor = LIGHTGRAY;
}

Maze::~Maze()
{
    walls.clear();
    intersections.clear();
}

void Maze::Initialize(int screenWidth, int screenHeight)
{
    width = screenWidth;
    height = screenHeight;
    
    walls.clear();
    intersections.clear();
    
    GenerateCityStreets();
}

void Maze::Render()
{
    // Draw background
    DrawRectangle(0, 0, width, height, BLACK);
    
    // Draw intersections first
    for (const auto& intersection : intersections)
    {
        DrawCircleV(intersection.position, intersection.radius, intersectionColor);
    }
    
    // Draw walls
    for (const auto& wall : walls)
    {
        DrawRectangleRec(wall.bounds, wall.color);
    }
    
    // Draw street grid lines for visual appeal
    for (int x = 0; x < width; x += cellSize)
    {
        DrawLine(x, 0, x, height, DARKGRAY);
    }
    for (int y = 0; y < height; y += cellSize)
    {
        DrawLine(0, y, width, y, DARKGRAY);
    }
}

bool Maze::CheckWallCollision(Rectangle bounds)
{
    for (const auto& wall : walls)
    {
        if (CheckCollisionRecs(bounds, wall.bounds))
        {
            return true;
        }
    }
    return false;
}

bool Maze::IsValidPosition(Vector2 position, float radius)
{
    Rectangle bounds = {position.x - radius, position.y - radius, radius * 2, radius * 2};
    return !CheckWallCollision(bounds);
}

void Maze::GenerateCityStreets()
{
    // Create a grid-based city street layout
    int cols = width / cellSize;
    int rows = height / cellSize;
    
    // Create main streets (every 3rd row/column)
    for (int i = 0; i < rows; i += 3)
    {
        for (int j = 0; j < cols; j++)
        {
            if (j % 3 == 0) // Intersection
            {
                AddIntersection(j * cellSize + cellSize/2, i * cellSize + cellSize/2);
            }
            else // Street
            {
                // Horizontal street
                if (i > 0 && i < rows - 1)
                {
                    AddWall(j * cellSize, i * cellSize + cellSize/2 - 5, cellSize, 10);
                }
            }
        }
    }
    
    for (int j = 0; j < cols; j += 3)
    {
        for (int i = 0; i < rows; i++)
        {
            if (i % 3 == 0) // Intersection
            {
                AddIntersection(j * cellSize + cellSize/2, i * cellSize + cellSize/2);
            }
            else // Street
            {
                // Vertical street
                if (j > 0 && j < cols - 1)
                {
                    AddWall(j * cellSize + cellSize/2 - 5, i * cellSize, 10, cellSize);
                }
            }
        }
    }
    
    // Add some buildings (walls) in empty spaces
    for (int i = 1; i < rows - 1; i++)
    {
        for (int j = 1; j < cols - 1; j++)
        {
            if (i % 3 != 0 && j % 3 != 0)
            {
                // Random chance to add a building
                if ((i + j) % 4 == 0)
                {
                    AddWall(j * cellSize + 5, i * cellSize + 5, cellSize - 10, cellSize - 10);
                }
            }
        }
    }
}

void Maze::AddWall(int x, int y, int w, int h)
{
    Wall wall;
    wall.bounds = {(float)x, (float)y, (float)w, (float)h};
    wall.color = sidewalkColor;
    walls.push_back(wall);
}

void Maze::AddIntersection(int x, int y)
{
    Intersection intersection;
    intersection.position = {(float)x, (float)y};
    intersection.radius = 15.0f;
    intersection.color = intersectionColor;
    intersections.push_back(intersection);
}

Vector2 Maze::GetRandomValidPosition(float radius)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disX(radius, width - radius);
    std::uniform_int_distribution<> disY(radius, height - radius);
    
    Vector2 position;
    int attempts = 0;
    
    do
    {
        position = {(float)disX(gen), (float)disY(gen)};
        attempts++;
    } while (!IsValidPosition(position, radius) && attempts < 100);
    
    return position;
}
