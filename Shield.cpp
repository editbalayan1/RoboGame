#include "Shield.h"
#include <algorithm>

Shield::Shield(int protectionShield):
    absorbDamage(protectionShield) {}

StatusType Shield::GetType() const {
    return StatusType::Shield;
}

std::string Shield::GetName() const {
    return "Щит";
}

void Shield::AddPower(int power) {
    absorbDamage += power;
}

int Shield::GetPower() const {
    return absorbDamage;
}

int Shield::OnTurnStart() { return 0; }
void Shield::OnTurnEnd() { return; }

bool Shield::BlocksMovement() const {
    return false;
}

bool Shield::BlocksAbilities() const {
    return false;
}

void Shield::OnAbilityAttempt() { return; }

int Shield::AbsorbDamage(int damage){
    int absorbed = std::min(damage, absorbDamage);
    absorbDamage -= absorbed;
    return damage - absorbed;
}
bool Shield::IsExpired() const {
    return absorbDamage <= 0;
}
