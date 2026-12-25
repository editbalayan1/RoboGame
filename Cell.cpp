#include "Cell.h"
#include <stdexcept>

Cell::Cell(bool isPassable)
    :isPassable(isPassable),
     hereRobot(nullptr){
}

bool Cell::InstallRobot(Robot& B){
    if (IsFree()){
        hereRobot = &B;
        return true;
    } else return false;
}

void Cell::RemoveRobot(){
    hereRobot = nullptr;
}

bool Cell::getIsPassable() const{
    return isPassable;
}

Robot* Cell::getHereRobot() const{
    return hereRobot;
}

bool Cell::IsFree() const{
    return (isPassable and hereRobot == nullptr);
}

void Cell::MakeImpassable(){
    if(hereRobot) throw std::logic_error("На клетке стоит робот, ее невозможно сделать непроходимой");
    else isPassable = false;
}

void Cell::AddStatus(StatusType type){
    statuses.push_back(type);
}

const std::vector<StatusType>& Cell::getStatuses() const{
    return statuses;
}

void Cell::RemoveStatusAt(int index){
    if (index >= 0 && index < static_cast<int>(statuses.size()))
        statuses.erase(statuses.begin() + index);
}