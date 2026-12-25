#pragma once
#include <string>
#include "AbilityContext.h"
class Field;
#include "AbilityData.h"

class IAbility{
    public:
        virtual ~IAbility() = 0;
        virtual bool Use(const AbilityContext& context) = 0;
        virtual int GetEnergyCost() const = 0;
        virtual std::string GetName() const = 0;
        virtual void Upgrade() = 0;
        virtual bool NeedsTarget() const = 0;
        virtual AbilityData GetData() const = 0;
};
inline IAbility::~IAbility() = default;