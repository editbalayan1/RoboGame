#include "StatusSet.h"
#include "Robot.h"
#include <utility>

void StatusSet::Add(std::unique_ptr<IStatus> status){
    for (auto& existing : statuses){
        if (existing->GetType() == status->GetType()){
            existing->AddPower(status->GetPower());
            return;
        }
    }
    statuses.push_back(std::move(status));
}

void StatusSet::RemoveExpired(){
    int i = 0;
    while (i < static_cast<int>(statuses.size())){
        if (statuses[i]->IsExpired()){
            statuses.erase(statuses.begin() + i);
        } else {
            ++i;
        }
    }
}

void StatusSet::StartTurn(Robot& owner){
    for (auto& status : statuses){
        int damage = status->OnTurnStart();
        if (damage > 0) owner.ChangeHealth(-damage);
    }
    RemoveExpired();
}

void StatusSet::EndTurn(){
    for (auto& status : statuses)
        status->OnTurnEnd();
    RemoveExpired();
}

bool StatusSet::CanMove() const{
    for (auto& status : statuses){
        if (status->BlocksMovement()) return false;
    }
    return true;
}

int StatusSet::AbsorbDamage(int damage){
    for (auto& status : statuses)
        damage = status->AbsorbDamage(damage);
    RemoveExpired();
    return damage;
}

bool StatusSet::BlockAbilities(){
    bool blocked = false;
    for (auto& status : statuses){
        if (status->BlocksAbilities())
            blocked = true;
    }
    if (blocked){
        for (auto& status : statuses)
            status->OnAbilityAttempt();
        RemoveExpired();
    }
    return blocked;
}

int StatusSet::Count() const{
    return static_cast<int>(statuses.size());
}

std::string StatusSet::GetName(int index) const{
    return statuses[index]->GetName();
}

int StatusSet::GetPower(int index) const{
    return statuses[index]->GetPower();
}

std::vector<StatusData> StatusSet::GetData() const{
    std::vector<StatusData> data;
    for (const auto& status : statuses){
        data.push_back({status->GetType(), status->GetPower(), status->BlocksMovement()});
    }
    return data;
}