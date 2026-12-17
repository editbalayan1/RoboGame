#pragma once
#include "IAbility.h"
class Field;

class LongRangeStrike : public IAbility{
    private:
        static constexpr int energyCost = 60;
        static constexpr int radius = 3;
        static constexpr double damageUpgradeFactor = 1.5;
        static constexpr int initialDealtDamage = 30;
        static constexpr int burningTurns = 2;
        Field& field;
        int dealtDamage;
        int upgrades = 0;
    public:
        LongRangeStrike(Field& field);
        bool Use(const AbilityContext& context) override;
        int GetEnergyCost() const override;
        std::string GetName() const override;
        void Upgrade() override;
        bool NeedsTarget() const override;
        AbilityData GetData() const override;
};