#pragma once
#include <vector>
#include "Robot.h"
#include "AbilityFactory.h"
#include "InputHandler.h"
#include "Visualizer.h"
#include "PlayerController.h"

class RankUpMenu{
    private:
        const AbilityFactory& abilityFactory;
        const InputHandler& inputHandler;
        const Visualizer& visualizer;
        std::vector<AbilityType> GetNotLearnedAbilities(const Robot& robot) const;
        bool ReadChoice(const PlayerController& controller, int count, int& index) const;
        bool ChooseReward(const Robot& robot, PlayerController& controller);
    public:
        RankUpMenu(const AbilityFactory& abilityFactory, const InputHandler& inputHandler, const Visualizer& visualizer);        
        bool HandleRankUps(const Robot& robot, PlayerController& controller);
};