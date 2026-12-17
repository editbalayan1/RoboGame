#pragma once
enum class AbilityType {Heal, StrikeAround, LongRangeStrike, Teleportation};

struct AbilityData{
    AbilityType type;
    int upgrades = 0;
};