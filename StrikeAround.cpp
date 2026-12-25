#include "StrikeAround.h"
#include "Robot.h"
#include "Field.h"
#include <algorithm>
#include "Overload.h"
#include <memory>

StrikeAround::StrikeAround(Field& field)
    : field(field), 
      radius(initialRadius) {
}

bool StrikeAround::Use(const AbilityContext& context){
    Robot& user = context.user;
    for (int y = 0; y < field.getLength(); ++y){
        for (int x = 0; x < field.getWidth(); ++x){
            if (not field.IsInRadius(user.getX(), user.getY(), x, y, radius)) continue;
            Robot* other = field.getCell(x, y).getHereRobot();
            if (other != nullptr and not user.IsFriendlyTo(*other)){
                user.DamageAnother(*other, dealtDamage);
                other->AddStatus(std::make_unique<Overload>(Overload::activePower));
            }
        }
    }
    return true;
}

int StrikeAround::GetEnergyCost() const{
    return energyCost;
}
std::string StrikeAround::GetName() const{
    return "Удар вокруг";
} 
void StrikeAround::Upgrade(){
    radius += radiusUpgradeStep;
    ++upgrades;
}           
bool StrikeAround::NeedsTarget() const{
    return false;
}

AbilityData StrikeAround::GetData() const{
    return {AbilityType::StrikeAround, upgrades};
}