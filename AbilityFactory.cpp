#include "AbilityFactory.h"
#include "Heal.h"
#include "StrikeAround.h"
#include "LongRangeStrike.h"
#include "Teleportation.h" 
#include <stdexcept>

std::unique_ptr<IAbility> AbilityFactory::Create(AbilityType type) const{
    switch (type){
        case AbilityType::Heal: return std::make_unique<Heal>();
        case AbilityType::StrikeAround: return std::make_unique<StrikeAround>(field);
        case AbilityType::LongRangeStrike: return std::make_unique<LongRangeStrike>(field);
        case AbilityType::Teleportation: return std::make_unique<Teleportation>(field, transfer, randomGenerator);
    }
    throw std::invalid_argument("Неизвестный вид способности");
}

AbilityFactory::AbilityFactory(Field& field, Transfer& transfer, RandomGenerator& randomGenerator)
    : field(field),
      transfer(transfer),
      randomGenerator(randomGenerator)
    {
}