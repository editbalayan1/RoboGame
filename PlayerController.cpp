#include "PlayerController.h"
#include <iostream>
#include <string>
#include <vector>
#include <utility>

PlayerController::PlayerController(Transfer& transfer, RobotRegistry& robotRegistry)
    :transfer(transfer),
     robotRegistry(robotRegistry){
}

bool PlayerController::TakeTurn(Command command, const Position* target){
    lastActionSucceeded = false;
    int index;
    if (GetAbilityIndex(command, index)){
        lastActionSucceeded = UseAbility(index, target);
        return !robotRegistry.HasEnemies();
    }

    switch (command){
        case Command::Up:
        case Command::Down:
        case Command::Left:
        case Command::Right:
            lastActionSucceeded = Move(command);
            return true;
        default:
            return false;
    }
}

bool PlayerController::LastActionSucceeded() const{
    return lastActionSucceeded;
}

bool PlayerController::Move(Command way){
    Robot* player = robotRegistry.getPlayer();

    if (player == nullptr || player->getHealth() == 0 ||
        !player->CanMove()) return false;

    if (!transfer.MakeStep(*player, way)) return false;

    robotRegistry.RemoveDead();
    return true;
}

bool PlayerController::UseAbility(int index, const Position* target){
    Robot* player = robotRegistry.getPlayer();
    if (player == nullptr || player->getHealth() == 0) 
        return false;
    if (!player->UseAbility(index, target)) return false;

    robotRegistry.RemoveDead();
    return true;
}

bool PlayerController::GetAbilityIndex(Command command, int& index) const{
    switch (command){
        case Command::SelectFirst:
            index = 0;
            break;
        case Command::SelectSecond:
            index = 1;
            break;
        case Command::SelectThird:
            index = 2;
            break;
        case Command::SelectFourth:
            index = 3;
            break;
        default:
            return false;
    }
    return true;
}

bool PlayerController::CanRankUp() const{
    const Robot* player = robotRegistry.getPlayer();

    return player != nullptr and player->getExperience() >= player->getRequiredExperience();
}

bool PlayerController::ApplyReward(bool learnNew, int index, const std::vector<AbilityType>& available, const AbilityFactory& factory){
    if (not CanRankUp() or index < 0) return false;
    Robot* player = robotRegistry.getPlayer();

    if (learnNew){
        if (index >= static_cast<int>(available.size())) return false;
        auto ability = factory.Create(available[index]);
        if (player->HasAbilityNamed(ability->GetName())) return false;
        player->AddAbility(std::move(ability));
    } else{
        if (index >= player->getAbilityCount()) return false;
        player->UpgradeAbility(index);
    }
    player->LevelUp();
    return true;
}