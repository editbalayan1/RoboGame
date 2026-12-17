#pragma once
#include "Transfer.h"
#include "Factory.h"
#include "RobotRegistry.h"
#include "AbilityFactory.h"
#include "RandomGenerator.h"
#include "LevelData.h"
#include "RobotData.h"
#include <vector>

class RobotPlacement{
    private:
        Transfer& transfer;
        Factory& factory;
        RobotRegistry& robotRegistry;
        static constexpr int startAttack= 40;
        static constexpr int startTreatment = 20;
        static constexpr int startRequiredExperience = 10;
        static constexpr int startVisibility = 2;
        RandomGenerator& randomGenerator;
        AbilityFactory abilityFactory;
        void GiveRandomEnemyAbility(Robot& enemy);
        void RestoreAbilities(Robot& robot, const RobotData& data);
    public:
        RobotPlacement(Transfer& transfer, Factory& factory, RobotRegistry& robotRegistry, RandomGenerator& randomGenerator, Field& field);
        void SpawnFactoryEnemy(int enemyRank);
        void InitialSetup(const RobotData& data, const LevelData& level);
        void RestoreRobots(const std::vector<RobotData>& robots);
    };