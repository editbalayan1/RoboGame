#pragma once
#include <memory>
#include "IStatus.h"

class StatusFactory {
    private:
        static constexpr int cellBurningTurns = 2;
        static constexpr int cellSlowdownTurns = 1;
        static constexpr int cellShieldAmount = 30;

    public:
        static constexpr int statusTypeCount = 4;
        std::unique_ptr<IStatus> Create(StatusType type, int power = noPower, bool blocksMovement = false) const;
};