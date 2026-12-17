#include "Field.h"
#include "Cell.h"
#include <stdexcept>
#include <vector>
#include <cstdlib>

Field::Field(std::vector<std::vector<bool>> passableGrid)
    :length(passableGrid.size()),
     width(passableGrid[0].size()){
if (length < minLength) throw std::invalid_argument("minLength должно быть не менее 3");
if (length > maxLength) throw std::invalid_argument("maxLength должно быть меньше 15");
if (width < minWidth) throw std::invalid_argument("minWidth должно быть не менее 3");
if (width > maxWidth) throw std::invalid_argument("maxWidth должно быть меньше 15");
for(int i = 0; i < length; ++i){
    std::vector<Cell> currentRow;
    for(int j = 0; j < width; ++j)
        currentRow.push_back(Cell(passableGrid[i][j]));
    grid.push_back(currentRow);
}
}

bool Field::IsInside(int x, int y) const{
    return x >= 0 and y >= 0 and 
        x < getWidth() and y < getLength();
}

int Field::getLength() const{
    return length;
}
int Field::getWidth() const{
    return width;
}
Cell& Field::getCell(int x, int y){
    return (grid[y][x]);
}

bool Field::IsInRadius(int centerX, int centerY, int x, int y, int radius) const{
    return IsInside(x, y)
        and std::abs(x - centerX) <= radius
        and std::abs(y - centerY) <= radius;
}
