#pragma once
#include "Field.h"
#include <vector>
#include "Transfer.h"
#include "Factory.h"
#include "Visualizer.h"
#include "ComputerController.h"
#include "RobotPlacement.h"
#include "AbilityFactory.h"
#include "RandomGenerator.h"
#include "RobotRegistry.h"
#include "PlayerController.h"
#include "PlayerMenu.h"
#include "InputHandler.h"
#include "CellStatusManager.h"
#include "LevelData.h"
#include "RobotData.h"
 
enum class GameResult {InProgress, Victory, Defeat, ExitToMenu, Load};
class GameLoop{
    private:
        static constexpr double energyRestoreFraction = 0.1;
        LevelData level;
        Robot* robo;
        RobotRegistry robotRegistry;
        RandomGenerator randomGenerator;
        CellStatusManager cellStatusManager;
        Transfer transfer;
        ComputerController computerController;
        Factory factory;
        RobotPlacement robotPlacement;
        PlayerController playerController;
        PlayerMenu playerMenu;
        void ComputerTurn();
        void RestoreEnergy();
        GameResult GameState();
    public:
        GameResult Run(RobotData& data, bool lastLevel);
        void Restore(const std::vector<RobotData>& robots, const KnownCells& knownCells, int counter);
        const LevelData& getLevel() const;
        GameLoop(const LevelData& initialLevel, Visualizer& visualizer, const InputHandler& inputHandler);
};