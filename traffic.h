#ifndef TRAFFIC_H
#define TRAFFIC_H

#include "raylib.h"
#include <vector>
#include <random>

enum VehicleType
{
    CAR,
    TRUCK,
    BUS,
    MOTORCYCLE
};

struct Vehicle
{
    Vector2 position;
    Vector2 velocity;
    VehicleType type;
    Color color;
    float speed;
    float size;
    bool isActive;
    
    // Traffic behavior
    float waitTime;
    bool isWaiting;
    Vector2 targetDirection;
};

class TrafficSystem
{
private:
    std::vector<Vehicle> vehicles;
    std::mt19937 rng;
    
    // Traffic settings
    int maxVehicles;
    float spawnRate;
    float lastSpawnTime;
    
    // Rush hour settings
    bool isRushHour;
    float rushHourTimer;
    float rushHourDuration;
    float normalSpawnRate;
    float rushHourSpawnRate;
    
    // Traffic patterns
    std::vector<Vector2> spawnPoints;
    std::vector<Vector2> directions;
    
public:
    TrafficSystem();
    ~TrafficSystem();
    
    void Initialize(int screenWidth, int screenHeight);
    void Update(float deltaTime);
    void Render();
    
    // Vehicle management
    void SpawnVehicle();
    void UpdateVehicle(Vehicle& vehicle, float deltaTime);
    void RemoveVehicle(int index);
    
    // Traffic control
    void StartRushHour();
    void EndRushHour();
    void SetTrafficDensity(float density);
    
    // Collision detection
    bool CheckVehicleCollision(Rectangle bounds);
    std::vector<Vehicle> GetVehicles() const { return vehicles; }
    
    // Traffic patterns
    void GenerateSpawnPoints(int screenWidth, int screenHeight);
    Vector2 GetRandomDirection();
    VehicleType GetRandomVehicleType();
    Color GetVehicleColor(VehicleType type);
    float GetVehicleSpeed(VehicleType type);
    float GetVehicleSize(VehicleType type);
    
    // Rush hour effects
    void UpdateRushHour(float deltaTime);
    bool IsRushHour() const { return isRushHour; }
};

#endif // TRAFFIC_H
