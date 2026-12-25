#pragma once
#include "PlayerController.h"
#include "InputHandler.h"
#include "RankUpMenu.h"
#include "Visualizer.h"
#include "Factory.h"
#include "KnownCells.h"
#include "AbilityFactory.h"
#include "LevelData.h"
#include "RobotRegistry.h"

class PlayerMenu{
    private:
        Field& field;
        Visualizer& visualizer;
        Factory& factory;
        const InputHandler& inputHandler;
        KnownCells knownCells;
        AbilityFactory abilityFactory;
        RankUpMenu rankUpMenu;
        void DrawField(Robot& player);
        bool ChooseTarget(Position& target);
    public:
        PlayerMenu(Field& field, Visualizer& visualizer,Factory& factory, Transfer& transfer,RandomGenerator& randomGenerator,const InputHandler& inputHandler);
        bool ChooseStartAbility(AbilityType& chosen);
        Command PlayTurn(PlayerController& controller, Robot& player, LevelData& level, const RobotRegistry& registry);
        void ShowResult(Robot& player, bool victory);
        void RestoreKnownCells(const KnownCells& savedCells);
};