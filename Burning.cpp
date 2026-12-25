#include "Burning.h"

Burning::Burning(int turns):
    turnsLeft(turns) {}

StatusType Burning::GetType() const {
    return StatusType::Burning;
}

std::string Burning::GetName() const {
    return "Горение";
}

void Burning::AddPower(int power) {
    turnsLeft += power;
}

int Burning::GetPower() const {
    return turnsLeft;
}

int Burning::OnTurnStart() {
    if (turnsLeft <= noPower) return 0;
    --turnsLeft;
    return damageForTurn;
}
void Burning::OnTurnEnd() { return; }

bool Burning::BlocksMovement() const {
    return false;
}

bool Burning::BlocksAbilities() const {
    return false;
}

void Burning::OnAbilityAttempt() { return; }

int Burning::AbsorbDamage(int damage) {
    return damage;
}

bool Burning::IsExpired() const {
    return turnsLeft <= 0;
}
