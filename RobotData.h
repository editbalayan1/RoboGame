#pragma once
#include "AbilityData.h"
#include "StatusData.h"
#include "Position.h"
#include <vector>

enum class RobotType{player, enemy, ally};

constexpr int startHealth = 100;
constexpr int startEnergy = 100;

struct RobotData{
    RobotType type = RobotType::player;
    Position position{0, 0};
    int rank = 1;
    int health = startHealth;
    int energy = startEnergy;
    int experience = 0;
    std::vector<AbilityData> abilities;
    std::vector<StatusData> statuses;
};