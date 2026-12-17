#pragma once
#include "Position.h"

class Robot;

struct AbilityContext{
    Robot& user;
    const Position* target = nullptr;
};