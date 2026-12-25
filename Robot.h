#pragma once
#include <vector>
#include <memory>
#include <string>
#include "IAbility.h"
#include "StatusSet.h"
#include "Position.h"
#include "RobotData.h"
class Transfer;
class Field;

class Robot{
    private:
        friend class Transfer;
        static constexpr int experiencePerRank = 10;
        static constexpr double rankGrowthFactor = 1.2;
        int maxHealth;
        int health;
        int attack;
        int treatment;
        int maxEnergy;
        int energy;
        int experience;
        int requiredExperience;
        RobotType type;
        int rank;
        int x;
        int y;
        int visibility;
        std::vector<std::unique_ptr<IAbility>> abilities;
        StatusSet statuses;

        void EstablishPosition(int newX, int newY);
        bool Iskilled(int healthOpponents);
        int IncreaseByRank(int value);
        void IncreaseStats();
    public:
        Robot(int maxHealth, int attack, int treatment, int maxEnergy, int requiredExperience, RobotType type, int visibility, int startRank = 1);

        int getHealth() const;
        int getMaxHealth() const;
        int getAttack() const;
        int getEnergy() const;
        int getMaxEnergy() const;
        int getExperience() const;
        int getRequiredExperience() const;
        RobotType getType() const;
        int getRank() const;
        int getVisibility() const;
        int getX() const;
        int getY() const;
        
        int getAbilityCount() const;
        std::string getAbilityName(int index) const;
        int getAbilityEnergyCost(int index) const;
        void UpgradeAbility(int index);
        bool HasAbilityNamed(const std::string& name) const;

        bool IsFriendlyTo(const Robot& B) const;
        void ChangeHealth(int correction);
        void ChangeEnergy(int correction);
        void DamageAnother(Robot& target, int damage);
        void AttackAnother(Robot& B);
        void LevelUp();
        void AddAbility(std::unique_ptr<IAbility> ability);
        bool UseAbility(int index, const Position* target = nullptr);

        void AddStatus(std::unique_ptr<IStatus> status);
        void StartTurn();   
        void EndTurn();          
        bool CanMove() const;     
        void TakeDamage(int damage);
        int getStatusCount() const;
        std::string getStatusName(int index) const;
        int getStatusPower(int index) const;
        bool AbilityNeedsTarget(int index) const;
        RobotData getRobotData() const;
        void RestoreProgress(int savedHealth, int savedExperience, int savedEnergy);
};