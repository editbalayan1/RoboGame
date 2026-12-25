#include "KnownCells.h"

KnownCells::KnownCells(int width, int height)
    :known(height, std::vector<bool>(width, false)){
}

void KnownCells::MakeKnown(int x, int y){
    known[y][x] = true;
}

bool KnownCells::IsKnown(int x, int y) const{
    return known[y][x];
}
void KnownCells::UpdateKnownCells(Field& field, const Robot& robo){
    for (int y = 0; y < field.getLength(); ++y){
        for (int x = 0; x < field.getWidth(); ++x){
            if (field.IsInRadius(robo.getX(), robo.getY(), x, y, robo.getVisibility())
                and not field.getCell(x, y).getIsPassable())
                MakeKnown(x, y);
        }
    }
}