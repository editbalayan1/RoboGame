#include "Overload.h"

Overload::Overload(int power) :
    isActive(power > noPower) {}

StatusType Overload::GetType() const {
    return StatusType::Overload;
}

std::string Overload::GetName() const {
    return "Перегрузка";
}

void Overload::AddPower(int power) {
    if (power > noPower) isActive = true;
}

int Overload::GetPower() const {
    return isActive ? activePower : noPower;
}

int Overload::OnTurnStart() { return 0; }
void Overload::OnTurnEnd() { return; }

bool Overload::BlocksMovement() const {
    return false;
}

bool Overload::BlocksAbilities() const {
    return isActive;
}

void Overload::OnAbilityAttempt() {
    isActive = false;
}

int Overload::AbsorbDamage(int damage) {
    return damage;
}

bool Overload::IsExpired() const {
    return !isActive;
}
