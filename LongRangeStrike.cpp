#include "LongRangeStrike.h"
#include "Robot.h"
#include "Field.h"
#include <cmath>
#include "Burning.h"
#include <memory>

LongRangeStrike::LongRangeStrike(Field& field)
    : field(field), 
      dealtDamage(initialDealtDamage) {
}


bool LongRangeStrike::Use(const AbilityContext& context){
    Robot& user = context.user;

    if (context.target == nullptr) return false;
    int targetX = context.target->x;
    int targetY = context.target->y;

    if (not field.IsInRadius(user.getX(), user.getY(), targetX, targetY, radius))
        return false;
    Robot* other = field.getCell(targetX, targetY).getHereRobot();

    if (other == nullptr or user.IsFriendlyTo(*other))
        return false;

    user.DamageAnother(*other, dealtDamage);
    other->AddStatus(std::make_unique<Burning>(burningTurns));

    return true;
}
int LongRangeStrike::GetEnergyCost() const{
    return energyCost;
}
std::string LongRangeStrike::GetName() const{
    return "Дальний удар";
}
void LongRangeStrike::Upgrade(){
    dealtDamage = round(dealtDamage * damageUpgradeFactor);
    ++upgrades;
}
bool LongRangeStrike::NeedsTarget() const{
    return true;
}

AbilityData LongRangeStrike::GetData() const{
    return {AbilityType::LongRangeStrike, upgrades};
}