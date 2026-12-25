#pragma once
#include "RandomGenerator.h"
#include "Transfer.h"

class ComputerController{
    private:
        RandomGenerator& randomGenerator;
        Transfer& transfer;
        static constexpr int targetRange = 5;
    public:
        ComputerController(Transfer& transfer, RandomGenerator& randomGenerator);
        void RandomMove(Robot& robot);
        void UseAbilities(Robot& robot);
};
