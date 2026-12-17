#pragma once
#include "IStatus.h"

class Slowdown : public IStatus{
    private:
        static constexpr int initialCountTurns = 1;
        int countTurns;
        bool isActive;
    public:
        Slowdown(int turns = initialCountTurns, bool active = false);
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
