#pragma once
#include "IStatus.h"

class Overload : public IStatus{
    private:

        bool isActive;
    public:
        static constexpr int activePower = 1;
        explicit Overload(int power = activePower);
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
