#include "traffic.h"
#include <algorithm>
#include <cmath>

TrafficSystem::TrafficSystem() : rng(std::random_device{}())
{
    maxVehicles = 20;
    spawnRate = 2.0f; // vehicles per second
    lastSpawnTime = 0.0f;
    
    isRushHour = false;
    rushHourTimer = 0.0f;
    rushHourDuration = 30.0f; // 30 seconds of rush hour
    normalSpawnRate = 2.0f;
    rushHourSpawnRate = 5.0f;
}

TrafficSystem::~TrafficSystem()
{
    vehicles.clear();
}

void TrafficSystem::Initialize(int screenWidth, int screenHeight)
{
    vehicles.clear();
    GenerateSpawnPoints(screenWidth, screenHeight);
    
    // Initialize directions (4 cardinal directions)
    directions = {
        {1, 0},   // Right
        {-1, 0},  // Left
        {0, 1},   // Down
        {0, -1}   // Up
    };
}

void TrafficSystem::Update(float deltaTime)
{
    UpdateRushHour(deltaTime);
    
    // Spawn new vehicles
    lastSpawnTime += deltaTime;
    if (lastSpawnTime >= 1.0f / spawnRate && vehicles.size() < maxVehicles)
    {
        SpawnVehicle();
        lastSpawnTime = 0.0f;
    }
    
    // Update existing vehicles
    for (int i = vehicles.size() - 1; i >= 0; i--)
    {
        UpdateVehicle(vehicles[i], deltaTime);
        
        // Remove vehicles that are off-screen
        if (vehicles[i].position.x < -50 || vehicles[i].position.x > 1250 ||
            vehicles[i].position.y < -50 || vehicles[i].position.y > 850)
        {
            RemoveVehicle(i);
        }
    }
}

void TrafficSystem::Render()
{
    for (const auto& vehicle : vehicles)
    {
        if (vehicle.isActive)
        {
            // Draw vehicle body
            DrawRectangleV(vehicle.position, {vehicle.size, vehicle.size * 0.6f}, vehicle.color);
            
            // Draw vehicle direction indicator
            Vector2 front = {
                vehicle.position.x + vehicle.targetDirection.x * vehicle.size * 0.5f,
                vehicle.position.y + vehicle.targetDirection.y * vehicle.size * 0.5f
            };
            DrawCircleV(front, 3, WHITE);
        }
    }
}

void TrafficSystem::SpawnVehicle()
{
    if (spawnPoints.empty()) return;
    
    Vehicle vehicle;
    
    // Random spawn point
    std::uniform_int_distribution<> spawnDist(0, spawnPoints.size() - 1);
    vehicle.position = spawnPoints[spawnDist(rng)];
    
    // Random direction
    vehicle.targetDirection = GetRandomDirection();
    vehicle.velocity = {
        vehicle.targetDirection.x * 50.0f,
        vehicle.targetDirection.y * 50.0f
    };
    
    // Random vehicle type
    vehicle.type = GetRandomVehicleType();
    vehicle.color = GetVehicleColor(vehicle.type);
    vehicle.speed = GetVehicleSpeed(vehicle.type);
    vehicle.size = GetVehicleSize(vehicle.type);
    
    vehicle.isActive = true;
    vehicle.waitTime = 0.0f;
    vehicle.isWaiting = false;
    
    vehicles.push_back(vehicle);
}

void TrafficSystem::UpdateVehicle(Vehicle& vehicle, float deltaTime)
{
    if (!vehicle.isActive) return;
    
    // Simple movement
    vehicle.position.x += vehicle.velocity.x * deltaTime;
    vehicle.position.y += vehicle.velocity.y * deltaTime;
    
    // Add some randomness to movement
    std::uniform_real_distribution<> randomDist(-0.1f, 0.1f);
    vehicle.velocity.x += randomDist(rng) * deltaTime;
    vehicle.velocity.y += randomDist(rng) * deltaTime;
    
    // Keep speed consistent
    float currentSpeed = sqrt(vehicle.velocity.x * vehicle.velocity.x + vehicle.velocity.y * vehicle.velocity.y);
    if (currentSpeed > 0)
    {
        vehicle.velocity.x = (vehicle.velocity.x / currentSpeed) * vehicle.speed;
        vehicle.velocity.y = (vehicle.velocity.y / currentSpeed) * vehicle.speed;
    }
}

void TrafficSystem::RemoveVehicle(int index)
{
    if (index >= 0 && index < vehicles.size())
    {
        vehicles.erase(vehicles.begin() + index);
    }
}

void TrafficSystem::StartRushHour()
{
    isRushHour = true;
    rushHourTimer = 0.0f;
    spawnRate = rushHourSpawnRate;
    maxVehicles = 35; // More vehicles during rush hour
}

void TrafficSystem::EndRushHour()
{
    isRushHour = false;
    spawnRate = normalSpawnRate;
    maxVehicles = 20;
}

void TrafficSystem::SetTrafficDensity(float density)
{
    spawnRate = normalSpawnRate * density;
    maxVehicles = (int)(20 * density);
}

bool TrafficSystem::CheckVehicleCollision(Rectangle bounds)
{
    for (const auto& vehicle : vehicles)
    {
        if (vehicle.isActive)
        {
            Rectangle vehicleBounds = {
                vehicle.position.x - vehicle.size/2,
                vehicle.position.y - vehicle.size/2,
                vehicle.size,
                vehicle.size
            };
            
            if (CheckCollisionRecs(bounds, vehicleBounds))
            {
                return true;
            }
        }
    }
    return false;
}

void TrafficSystem::GenerateSpawnPoints(int screenWidth, int screenHeight)
{
    spawnPoints.clear();
    
    // Create spawn points around the edges of the screen
    int spacing = 80;
    
    // Top edge
    for (int x = 0; x < screenWidth; x += spacing)
    {
        spawnPoints.push_back({(float)x, -30.0f});
    }
    
    // Bottom edge
    for (int x = 0; x < screenWidth; x += spacing)
    {
        spawnPoints.push_back({(float)x, (float)screenHeight + 30.0f});
    }
    
    // Left edge
    for (int y = 0; y < screenHeight; y += spacing)
    {
        spawnPoints.push_back({-30.0f, (float)y});
    }
    
    // Right edge
    for (int y = 0; y < screenHeight; y += spacing)
    {
        spawnPoints.push_back({(float)screenWidth + 30.0f, (float)y});
    }
}

Vector2 TrafficSystem::GetRandomDirection()
{
    std::uniform_int_distribution<> dirDist(0, directions.size() - 1);
    return directions[dirDist(rng)];
}

VehicleType TrafficSystem::GetRandomVehicleType()
{
    std::uniform_int_distribution<> typeDist(0, 3);
    return (VehicleType)typeDist(rng);
}

Color TrafficSystem::GetVehicleColor(VehicleType type)
{
    switch (type)
    {
        case CAR: return BLUE;
        case TRUCK: return RED;
        case BUS: return GREEN;
        case MOTORCYCLE: return ORANGE;
        default: return WHITE;
    }
}

float TrafficSystem::GetVehicleSpeed(VehicleType type)
{
    switch (type)
    {
        case CAR: return 80.0f;
        case TRUCK: return 50.0f;
        case BUS: return 60.0f;
        case MOTORCYCLE: return 100.0f;
        default: return 70.0f;
    }
}

float TrafficSystem::GetVehicleSize(VehicleType type)
{
    switch (type)
    {
        case CAR: return 30.0f;
        case TRUCK: return 40.0f;
        case BUS: return 35.0f;
        case MOTORCYCLE: return 20.0f;
        default: return 30.0f;
    }
}

void TrafficSystem::UpdateRushHour(float deltaTime)
{
    if (isRushHour)
    {
        rushHourTimer += deltaTime;
        if (rushHourTimer >= rushHourDuration)
        {
            EndRushHour();
        }
    }
    else
    {
        // Random chance to start rush hour
        std::uniform_real_distribution<> rushDist(0.0f, 1.0f);
        if (rushDist(rng) < 0.001f) // 0.1% chance per frame
        {
            StartRushHour();
        }
    }
}
