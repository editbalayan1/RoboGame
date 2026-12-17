#include "Heal.h"
#include "Robot.h"
#include <cmath>
#include "Shield.h"
#include <memory>

Heal::Heal()
    :healAmount(startHealAmount){
}

bool Heal::Use(const AbilityContext& context){
    Robot& user = context.user;
    int excess = user.getHealth() + healAmount - user.getMaxHealth();
    user.ChangeHealth(healAmount);

    if (excess > 0)
        user.AddStatus(std::make_unique<Shield>(excess));

    return true;
}

int Heal::GetEnergyCost() const{
    return energyCost;
}

std::string Heal::GetName() const{
    return "Лечение";
}

void Heal::Upgrade(){
    healAmount = round(healAmount * upgradeFactor);
    ++upgrades;
}

bool Heal::NeedsTarget() const{
    return false;
}

AbilityData Heal::GetData() const{
    return {AbilityType::Heal, upgrades};
}