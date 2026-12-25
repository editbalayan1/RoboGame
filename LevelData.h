#pragma once
#include "Field.h"
#include "Position.h"
#include <vector>
enum class GameMode{Fixed = 1, Random, Endless};

struct LevelData{
    Field field;
    Position playerStart;
    std::vector<Position> enemyStarts;
    std::vector<Position> allyStarts;
    Position factoryPosition;
    int factoryPeriod;
    int enemyRank;
    GameMode mode = GameMode::Fixed;
    int levelIndex = 0;
};