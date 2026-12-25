#pragma once
#include "IAbility.h"
class Field;
class Transfer;
class RandomGenerator;

class Teleportation : public IAbility{
    private:
        static constexpr int initialEnergyCost = 50;
        static constexpr int radius = 5;
        static constexpr int energyCostReductionStep = 10;
        static constexpr int minimumEnergyCost = 10;
        Field& field;
        Transfer& transfer;
        RandomGenerator& randomGenerator;
        int energyCost;
        int upgrades = 0;
    public:
        Teleportation(Field& field, Transfer& transfer, RandomGenerator& randomGenerator);
        bool Use(const AbilityContext& context) override;
        int GetEnergyCost() const override;
        std::string GetName() const override;
        void Upgrade() override;
        bool NeedsTarget() const override;
        AbilityData GetData() const override;
};
