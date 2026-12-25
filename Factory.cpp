#include "Factory.h"
#include <stdexcept>

Factory::Factory(int howOften, int x, int y, Field& field)
    :howOften(howOften),
     x(x),
     y(y),
     moveCounter(1),
     field(field){
if (x+1 >= field.getWidth() or y+2 >= field.getLength()) throw std::invalid_argument("Некорректные x или y для фабрики: фабрика выходит за пределы поля.");
    MakeCellsImpassable();
    }

void Factory::MakeCellsImpassable(){
    field.getCell(x, y).MakeImpassable();
    field.getCell(x + 1, y).MakeImpassable();
    field.getCell(x + 1, y + 1).MakeImpassable();
    field.getCell(x, y + 1).MakeImpassable();
}

bool Factory::IsTimeCreate() const{
    return (moveCounter == howOften);
}
void Factory::IncreaseCounter(){
    if (IsTimeCreate()) moveCounter = 1;
    else ++moveCounter;
}

bool Factory::EnemyPositionFree(int& newX, int& newY) const{
    if (field.getCell(x, y+2).IsFree()){
        newX = x;
        newY = y+2;
        return true;
    } else return false;
}

int Factory::getX() const{
    return x;
}
int Factory::getY() const{
    return y;
}

int Factory::getMoveCounter() const{
    return moveCounter;
}

void Factory::RestoreCounter(int counter){
    if (counter < 1 or counter > howOften)
        throw std::invalid_argument("Неверный счётчик фабрики");
    moveCounter = counter;
}