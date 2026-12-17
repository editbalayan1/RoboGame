#pragma once
#include "IAbility.h"

class Heal : public IAbility{
    private:
        static constexpr int energyCost = 40;
        static constexpr double upgradeFactor = 1.5;
        static constexpr int startHealAmount = 40;
        int healAmount;
        int upgrades = 0;
    public:
        Heal();
        bool Use(const AbilityContext& context) override;
        int GetEnergyCost() const override;
        std::string GetName() const override;
        void Upgrade() override;
        bool NeedsTarget() const override;
        AbilityData GetData() const override;
};