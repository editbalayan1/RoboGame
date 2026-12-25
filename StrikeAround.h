#pragma once
#include "IAbility.h"

class StrikeAround : public IAbility{
    private:
        static constexpr int energyCost = 50;
        static constexpr int initialRadius = 1;
        static constexpr int radiusUpgradeStep = 1;
        static constexpr int dealtDamage = 20;
        Field& field;
        int radius;
        int upgrades = 0;
    public:
        StrikeAround(Field& field);
        bool Use(const AbilityContext& context) override;
        int GetEnergyCost() const override;
        std::string GetName() const override;
        void Upgrade() override;
        bool NeedsTarget() const override;
        AbilityData GetData() const override;
};