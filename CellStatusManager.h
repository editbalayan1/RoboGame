#pragma once
#include "RandomGenerator.h"
#include "Field.h"
#include "Robot.h"
#include "StatusFactory.h"

class CellStatusManager {
    private:
        static constexpr int noStatusChance = 60;    
        static constexpr int oneStatusChance = 30;
        static constexpr int twoStatusChance = 10;
        static constexpr int percentTotal = noStatusChance + oneStatusChance + twoStatusChance;
        RandomGenerator& randomGenerator;
        StatusFactory factory;
        int RollStatusCount();
    public:
        CellStatusManager(RandomGenerator& randomGenerator);
        StatusType RollStatusType();
        void FillField(Field& field);
        void ActivateStatuses(Robot& robot, Cell& cell);
};