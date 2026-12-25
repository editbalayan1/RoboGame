#pragma once
#include <vector>
#include "Cell.h"

class Field{
    private:
        std::vector<std::vector<Cell>> grid;
        int static const maxLength = 15;
        int static const minLength = 3;
        int static const maxWidth = 15;
        int static const minWidth = 3;
        int length;
        int width;
    public:
        Field(std::vector<std::vector<bool>> passableGrid);
        bool IsInside(int x, int y) const;
        int getLength() const;
        int getWidth() const;
        Cell& getCell(int x, int y);
        bool IsInRadius(int centerX, int centerY, int x, int y, int radius) const;
};