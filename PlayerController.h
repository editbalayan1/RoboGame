#pragma once
#include "Command.h"
#include "Transfer.h"
#include "RobotRegistry.h"
#include "Position.h"
#include "AbilityFactory.h"
#include <vector>

class PlayerController{
    private:
        Transfer& transfer;
        RobotRegistry& robotRegistry;
        bool Move(Command way);
        bool UseAbility(int index, const Position* target);
        bool lastActionSucceeded = false;
    public:
        PlayerController(Transfer& transfer, RobotRegistry& robotRegistry);
        bool TakeTurn(Command command, const Position* target = nullptr);
        bool LastActionSucceeded() const;
        bool GetAbilityIndex(Command command, int& index) const;
        bool CanRankUp() const;
        bool ApplyReward(bool learnNew, int index, const std::vector<AbilityType>& available, const AbilityFactory& factory);
};