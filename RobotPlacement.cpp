#include "RobotPlacement.h"
#include <utility>
#include "StatusFactory.h"
#include <stdexcept>

void RobotPlacement::GiveRandomEnemyAbility(Robot& enemy){
    if (randomGenerator.GetInt(0, 1) == 0) enemy.AddAbility(abilityFactory.Create(AbilityType::Heal));
    else enemy.AddAbility(abilityFactory.Create(AbilityType::Teleportation));
}

RobotPlacement::RobotPlacement(Transfer& transfer, Factory& factory, RobotRegistry& robotRegistry, RandomGenerator& randomGenerator, Field& field)
    :transfer(transfer),
     factory(factory),
     robotRegistry(robotRegistry),
     randomGenerator(randomGenerator),
     abilityFactory(field, transfer, randomGenerator){
}

void RobotPlacement::SpawnFactoryEnemy(int enemyRank){
    if (factory.IsTimeCreate()){
        int newX, newY;
        if (factory.EnemyPositionFree(newX, newY)){
            Robot* newEnemy = new Robot(startHealth, startAttack, startTreatment, startEnergy, startRequiredExperience, RobotType::enemy, startVisibility, enemyRank);
            GiveRandomEnemyAbility(*newEnemy);
            transfer.PlaceRobot(*newEnemy, newX, newY);
            robotRegistry.AddEnemy(newEnemy);
        }
    }
    factory.IncreaseCounter();
}

void RobotPlacement::InitialSetup(const RobotData& data, const LevelData& level){
    Robot* player = new Robot(startHealth, startAttack, startTreatment, startEnergy, startRequiredExperience, RobotType::player, startVisibility, data.rank);
    robotRegistry.SetPlayer(player);
    player->RestoreProgress(data.health, data.experience, player->getMaxEnergy());
    RestoreAbilities(*player, data);
    transfer.PlaceRobot(*player, level.playerStart.x, level.playerStart.y);

    for (Position pos : level.allyStarts){
        Robot* ally = new Robot(startHealth, startAttack, startTreatment, startEnergy,
            startRequiredExperience, RobotType::ally, startVisibility);
        transfer.PlaceRobot(*ally, pos.x, pos.y);
        robotRegistry.AddAlly(ally);
    }

    for (Position pos : level.enemyStarts){
        Robot* enemy = new Robot(startHealth, startAttack, startTreatment, startEnergy,
            startRequiredExperience, RobotType::enemy, startVisibility, level.enemyRank);
        GiveRandomEnemyAbility(*enemy);
        transfer.PlaceRobot(*enemy, pos.x, pos.y);
        robotRegistry.AddEnemy(enemy);
    }
}

void RobotPlacement::RestoreAbilities(Robot& robot, const RobotData& data){
    for (const AbilityData& saved : data.abilities){
        auto ability = abilityFactory.Create(saved.type);
        for (int i = 0; i < saved.upgrades; ++i){
            ability->Upgrade();
        }
        robot.AddAbility(std::move(ability));
    }
}

void RobotPlacement::RestoreRobots(const std::vector<RobotData>& robots){
    StatusFactory statusFactory;
    for (const RobotData& data : robots){
        Robot* robot = new Robot(startHealth, startAttack, startTreatment, startEnergy, startRequiredExperience, data.type, startVisibility, data.rank);

        if (data.type == RobotType::player) robotRegistry.SetPlayer(robot);
        else if (data.type == RobotType::enemy) robotRegistry.AddEnemy(robot);
        else robotRegistry.AddAlly(robot);

        robot->RestoreProgress(data.health, data.experience, data.energy);
        RestoreAbilities(*robot, data);
        for (const StatusData& status : data.statuses){
            robot->AddStatus(statusFactory.Create(status.type,
                status.power, status.blocksMovement));
        }
        if (not transfer.PlaceRobot(*robot, data.position.x, data.position.y))
            throw std::runtime_error("Не удалось разместить робота");
    }
}