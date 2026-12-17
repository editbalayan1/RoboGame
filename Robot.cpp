#include "Robot.h"
#include <stdexcept> 
#include <cmath>
#include <utility>

void Robot::EstablishPosition(int newX, int newY){
    x = newX;
    y = newY;
}

bool Robot::Iskilled(int healthOpponents){
    if (healthOpponents == 0){
        experience += (rank * experiencePerRank);
        return true;
    } else return false;
}
int Robot::IncreaseByRank(int value){
    return round(value * rankGrowthFactor);
}

Robot::Robot(int maxHealth, int attack, int treatment,
    int maxEnergy, int requiredExperience, RobotType type, int visibility, int startRank)
    :maxHealth(maxHealth),
        health(maxHealth),
        attack(attack),
        treatment(treatment),
        maxEnergy(maxEnergy),
        energy(maxEnergy),
        experience(0),
        requiredExperience(requiredExperience),
        type(type),
        rank(startRank),
        visibility(visibility){
if (maxHealth < 1) throw std::invalid_argument("maxHealth должно быть положительным числом");
if (attack < 1) throw std::invalid_argument("attack должно быть положительным числом");
if (treatment < 1) throw std::invalid_argument("treatment должно быть положительным числом");
if (maxEnergy < 1) throw std::invalid_argument("maxEnergy должно быть положительным числом");
if (requiredExperience < 1) throw std::invalid_argument("requiredExperience должно быть положительным числом");
if (visibility < 1)throw std::invalid_argument("visibility должно быть положительным числом");
if (startRank < 1) throw std::invalid_argument("Ранг должен быть положительным числом");
for (int i = 1; i < startRank; ++i){
    IncreaseStats();
}
health = this->maxHealth;
energy = this->maxEnergy;
}

int Robot::getHealth() const{
    return health;
}
int Robot::getMaxHealth() const{
    return maxHealth;
}
int Robot::getAttack() const{
    return attack;
}
int Robot::getEnergy() const{
    return energy;
}
int Robot::getMaxEnergy() const{
    return maxEnergy;
}
int Robot::getExperience() const{
    return experience;
}
int Robot::getRequiredExperience() const{
    return requiredExperience;
}
RobotType Robot::getType() const{
    return type;
}
int Robot::getRank() const{
    return rank;
}
int Robot::getVisibility() const{
    return visibility;
}
int Robot::getX() const{
    return x;
}
int Robot::getY() const{
    return y;
}

int Robot::getAbilityCount() const{
    return static_cast<int>(abilities.size());
}

std::string Robot::getAbilityName(int index) const{
    return abilities[index]->GetName();
}

int Robot::getAbilityEnergyCost(int index) const{
    return abilities[index]->GetEnergyCost();
}

void Robot::UpgradeAbility(int index) {
    if (index >= 0 && index < static_cast<int>(abilities.size())) {
        abilities[index]->Upgrade();
    }
}

bool Robot::HasAbilityNamed(const std::string& name) const{
    for (const auto& ability : abilities)
        if (ability->GetName() == name) return true;
    return false;
}

bool Robot::IsFriendlyTo(const Robot& B) const{
    if (type == B.getType())
        return true;
    else if ((type == RobotType::player and B.getType() == RobotType::ally)
          or (type == RobotType::ally and B.getType() == RobotType::player))
        return true;
    else return false;
}

void Robot::ChangeHealth(int correction){
    int tmp = health + correction;
    if (tmp >= 0 and tmp <= maxHealth) health = tmp ;
    else if (tmp < 0) health = 0 ;
    else health = maxHealth ;
}
void Robot::ChangeEnergy(int correction){
    int tmp = energy + correction;
    if (tmp >= 0 and tmp <= maxEnergy) energy = tmp ;
    else if (tmp < 0) energy = 0 ;
    else energy = maxEnergy;
}

void Robot::DamageAnother(Robot& target, int damage){
    if (target.getHealth() != 0){
        target.TakeDamage(damage);
        Iskilled(target.getHealth());
    }
}

void Robot::AttackAnother(Robot& B){
    if (B.getHealth() != 0){
        if (not IsFriendlyTo(B)) DamageAnother(B, attack);
        else B.ChangeHealth(treatment);
    }
}

void Robot::IncreaseStats(){
    maxHealth = IncreaseByRank(maxHealth);
    maxEnergy = IncreaseByRank(maxEnergy);
    attack = IncreaseByRank(attack);
    treatment = IncreaseByRank(treatment);
    requiredExperience = IncreaseByRank(requiredExperience);
    visibility = IncreaseByRank(visibility);
}

void Robot::LevelUp(){
    if (experience >= requiredExperience){
        rank += 1;
        experience -= requiredExperience;
        IncreaseStats();
    }
}

void Robot::AddAbility(std::unique_ptr<IAbility> ability){
   abilities.push_back(std::move(ability));
}

bool Robot::UseAbility(int index, const Position* target){
    if (index < 0 or index >= static_cast<int>(abilities.size())) return false;
    if (statuses.BlockAbilities()) return false;
    int cost = abilities[index]->GetEnergyCost();
    if (cost > energy) return false;
    AbilityContext context{*this, target};
    if (not abilities[index]->Use(context)) return false;
    ChangeEnergy(-cost);
    return true;
}

void Robot::AddStatus(std::unique_ptr<IStatus> status) {
    statuses.Add(std::move(status));
}

void Robot::StartTurn(){ 
    statuses.StartTurn(*this); 
}

void Robot::EndTurn(){ 
    statuses.EndTurn(); 
}

bool Robot::CanMove() const { 
    return statuses.CanMove(); 
}

void Robot::TakeDamage(int damage){
    ChangeHealth(-statuses.AbsorbDamage(damage)); 
}

int Robot::getStatusCount() const{
    return statuses.Count();
}

std::string Robot::getStatusName(int index) const{
    return statuses.GetName(index);
}

int Robot::getStatusPower(int index) const{
    return statuses.GetPower(index);
}

bool Robot::AbilityNeedsTarget(int index) const{
    if (index < 0 || index >= getAbilityCount()) return false;
    return abilities[index]->NeedsTarget();
}

RobotData Robot::getRobotData() const{
    RobotData data;

    data.type = type;
    data.position = {x, y};
    data.rank = rank;
    data.health = health;
    data.energy = energy;
    data.experience = experience;
    data.statuses = statuses.GetData();

    for (const auto& ability : abilities){
        data.abilities.push_back(ability->GetData());
    }
    return data;
}

void Robot::RestoreProgress(int savedHealth, int savedExperience, int savedEnergy){
    if (savedHealth < 1 or savedHealth > maxHealth or savedExperience < 0)
        throw std::invalid_argument("Некорректное здоровье или опыт");
    if (savedEnergy < 0 or savedEnergy > maxEnergy)
        throw std::invalid_argument("Некорректная энергия");
    health = savedHealth;
    experience = savedExperience;
    energy = savedEnergy;
}