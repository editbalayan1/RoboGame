#include "Teleportation.h"
#include "Robot.h"
#include "Field.h"
#include "Transfer.h"
#include <algorithm>
#include <cmath>
#include "RandomGenerator.h"

Teleportation::Teleportation(Field& field, Transfer& transfer, RandomGenerator& randomGenerator)
    : field(field),
      transfer(transfer),
      randomGenerator(randomGenerator),
      energyCost(initialEnergyCost) {
}

bool Teleportation::Use(const AbilityContext& context){
    Robot& user = context.user;
    int targetX;
    int targetY;

    if (user.getType() == RobotType::player){
        if (context.target == nullptr) return false;

        targetX = context.target->x;
        targetY = context.target->y;
    } else {
        targetX = user.getX() + randomGenerator.GetInt(-radius, radius);
        targetY = user.getY() + randomGenerator.GetInt(-radius, radius);
    }

    if (not field.IsInRadius(user.getX(), user.getY(), targetX, targetY, radius))
        return false;

    if (not field.getCell(targetX, targetY).IsFree())
        return false;

    return transfer.MakeMove(user, targetX, targetY);
}

int Teleportation::GetEnergyCost() const{
    return energyCost;
}
std::string Teleportation::GetName() const{
    return "Телепортация";
}
void Teleportation::Upgrade(){
    energyCost = std::max(minimumEnergyCost, energyCost - energyCostReductionStep);
    ++upgrades;
}
bool Teleportation::NeedsTarget() const{
    return true;
}

AbilityData Teleportation::GetData() const{
    return {AbilityType::Teleportation, upgrades};
}