#pragma once
#include "IStatus.h"

class Shield : public IStatus{
    private:
        int absorbDamage;
    public:
        Shield(int protectionShield);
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
