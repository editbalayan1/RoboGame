#include "StatusFactory.h"
#include "Slowdown.h"
#include "Overload.h"
#include "Burning.h"
#include "Shield.h"
#include <stdexcept>

std::unique_ptr<IStatus> StatusFactory::Create(StatusType type, int power, bool blocksMovement) const{
    switch (type){
        case StatusType::Slowdown:
            if (power == noPower) power = cellSlowdownTurns;
            return std::make_unique<Slowdown>(power, blocksMovement);
        case StatusType::Overload:
            if (power == noPower) power = Overload::activePower;
            return std::make_unique<Overload>(power);
        case StatusType::Burning:
            if (power == noPower) power = cellBurningTurns;
            return std::make_unique<Burning>(power);
        case StatusType::Shield:
            if (power == noPower) power = cellShieldAmount;
            return std::make_unique<Shield>(power);
    }
    throw std::invalid_argument("Неизвестный вид статуса");
}