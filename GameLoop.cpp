#include "GameLoop.h"
#include <cmath>
#include "Robot.h"

void GameLoop::ComputerTurn(){
    for (Robot* enemy : robotRegistry.getEnemies()){
        enemy->StartTurn();
        if (enemy->getHealth() == 0) continue;
        computerController.UseAbilities(*enemy);
        if (enemy->CanMove())
            computerController.RandomMove(*enemy);
        enemy->EndTurn();
        enemy->LevelUp();
    }
    for (Robot* ally : robotRegistry.getAllies()){
        ally->StartTurn();
        if (ally->getHealth() == 0) continue;
        if (ally->CanMove())
            computerController.RandomMove(*ally);
        ally->EndTurn();
        ally->LevelUp();
    }
    robotRegistry.RemoveDead();
}

void GameLoop::RestoreEnergy(){
    robo->ChangeEnergy(round(robo->getMaxEnergy() * energyRestoreFraction));
    for (Robot* enemy : robotRegistry.getEnemies())
        enemy->ChangeEnergy(round(enemy->getMaxEnergy() * energyRestoreFraction));
    for (Robot* ally : robotRegistry.getAllies())
        ally->ChangeEnergy(round(ally->getMaxEnergy() * energyRestoreFraction));
}
GameResult GameLoop::GameState(){
    if (robo->getHealth() == 0) return GameResult::Defeat;
    if (not robotRegistry.HasEnemies()) return GameResult::Victory;
    return GameResult::InProgress;
}

GameLoop::GameLoop(const LevelData& initialLevel, Visualizer& visualizer, const InputHandler& inputHandler)
    :level(initialLevel),
     robo(nullptr),
     robotRegistry(level.field),
     cellStatusManager(randomGenerator),
     transfer(level.field, cellStatusManager),
     computerController(transfer, randomGenerator),
     factory(level.factoryPeriod, level.factoryPosition.x, level.factoryPosition.y, level.field),
     robotPlacement(transfer, factory, robotRegistry, randomGenerator, level.field),
     playerController(transfer, robotRegistry),
     playerMenu(level.field, visualizer, factory, transfer, randomGenerator, inputHandler){
}

GameResult GameLoop::Run(RobotData& data, bool lastLevel){
    bool loaded =robotRegistry.getPlayer() != nullptr;
    if (not loaded and data.abilities.empty()){
        AbilityType chosen;
        if (not playerMenu.ChooseStartAbility(chosen))
            return GameResult::ExitToMenu;
        data.abilities.push_back({chosen, 0});
    }

    if(not loaded) 
        robotPlacement.InitialSetup(data, level);
    robo = robotRegistry.getPlayer();

    while (GameState() == GameResult::InProgress){
        if (not loaded){
            robotPlacement.SpawnFactoryEnemy(level.enemyRank);
            robo->StartTurn();
        }
        loaded = false;
        if (GameState() != GameResult::InProgress) break;
        Command command = playerMenu.PlayTurn(playerController, *robo, level, robotRegistry);
        if (command == Command::OpenMenu) return GameResult::ExitToMenu;
        if (command == Command::Load) return GameResult::Load;
        robo->EndTurn();
        if (GameState() != GameResult::InProgress) break;
        ComputerTurn();
        RestoreEnergy();
    }

    GameResult result = GameState();
    if (result == GameResult::Victory)
        data = robo->getRobotData();
    if (result == GameResult::Defeat or lastLevel)
        playerMenu.ShowResult(*robo, result == GameResult::Victory);
    return result;
}

void GameLoop::Restore(const std::vector<RobotData>& robots, const KnownCells& knownCells, int counter){
    factory.RestoreCounter(counter);
    playerMenu.RestoreKnownCells(knownCells);
    robotPlacement.RestoreRobots(robots);
}

const LevelData& GameLoop::getLevel() const{
    return level;
}