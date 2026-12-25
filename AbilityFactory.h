#pragma once
#include <memory>
#include "IAbility.h"
class Field;
class Transfer;
class RandomGenerator;
#include "AbilityData.h"

class AbilityFactory{
    public:
        static constexpr int abilityTypeCount = 4;
        std::unique_ptr<IAbility> Create(AbilityType type) const;
        AbilityFactory(Field& field, Transfer& transfer, RandomGenerator& randomGenerator);
    private:
        Field& field;
        Transfer& transfer;
        RandomGenerator& randomGenerator;
};