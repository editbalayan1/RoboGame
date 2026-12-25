#pragma once
#include <vector>
#include "Field.h"
#include "Robot.h"

class KnownCells{
    private:
        std::vector<std::vector<bool>> known;
    public:
        KnownCells(int width, int height);
        void MakeKnown(int x, int y);
        bool IsKnown(int x, int y) const;
        void UpdateKnownCells(Field& field, const Robot& robot);
};