#include "Slowdown.h"

Slowdown::Slowdown(int turns, bool active)
    :countTurns(turns),
     isActive(active){}

StatusType Slowdown::GetType() const {
    return StatusType::Slowdown;
}

std::string Slowdown::GetName() const {
    return "Замедление";
}

void Slowdown::AddPower(int power) {
    countTurns += power;
}

int Slowdown::GetPower() const {
    return countTurns;
}

int Slowdown::OnTurnStart(){
    isActive = countTurns > noPower;
    return 0;
}

void Slowdown::OnTurnEnd() {
    if (isActive)
        countTurns -= 1;
}
bool Slowdown::BlocksMovement() const {
    return isActive;
}

bool Slowdown::BlocksAbilities() const {
    return false;
}

void Slowdown::OnAbilityAttempt() { return; }
int Slowdown::AbsorbDamage(int damage) {
    return damage;
}

bool Slowdown::IsExpired() const {
    return countTurns <= 0;
}
