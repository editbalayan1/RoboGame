#pragma once
#include "IStatus.h"

class Burning : public IStatus{
    private:
        static constexpr int damageForTurn = 10;
        int turnsLeft;
    public:
        Burning(int turns);
        StatusType GetType() const override;
        std::string GetName() const override;
        void AddPower(int power) override;
        int GetPower() const override;
        int OnTurnStart() override;
        void OnTurnEnd() override;
        bool BlocksMovement() const override;
        bool BlocksAbilities() const override;
        void OnAbilityAttempt() override;
        bool IsExpired() const override;
        int AbsorbDamage(int damage) override;
};
