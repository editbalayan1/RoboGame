#pragma once
#include "Field.h"

class Factory{
    private:
        int howOften;
        int x;
        int y;
        int moveCounter;
        Field& field;
        void MakeCellsImpassable();
    public:
        Factory(int howOften, int x, int y, Field& field);
        bool IsTimeCreate() const;
        void IncreaseCounter();  
        bool EnemyPositionFree(int& newX, int& newY) const;
        int getX() const;
        int getY() const;
        int getMoveCounter() const;
        void RestoreCounter(int counter);
};