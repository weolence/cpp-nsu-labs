#include "../include/lifeLogic.h"

LifeLogic::LifeLogic() {
    grid.resize(sideLength, std::vector<bool>(sideLength, false));
}

size_t LifeLogic::getSideLength() const {
    return sideLength;
}

void LifeLogic::updateGrid() {
    std::vector<std::vector<bool>> newGrid(sideLength, std::vector<bool>(sideLength, false));

    for(size_t i = 0; i < sideLength; ++i) {
        for(size_t j = 0; j < sideLength; ++j) {
            size_t aliveNeighbours = countAliveNeighbours(i, j);
            if(grid[i][j]) {
                if(aliveNeighbours == 2 || aliveNeighbours == 3) {
                    newGrid[i][j] = true;
                }
            } else if(aliveNeighbours == 3) {
                newGrid[i][j] = true;
            }
        }
    }

    grid = newGrid;
}

void LifeLogic::resetGrid() {
    grid.assign(sideLength, std::vector<bool>(sideLength, false));
}

void LifeLogic::resizeGrid(const size_t newSideLength) {
    std::vector<std::vector<bool>> newGrid;
    newGrid.resize(newSideLength, std::vector<bool>(newSideLength, false));
    for(size_t i = 0; i < sideLength; ++i) {
        for(size_t j = 0; j < sideLength; ++j) {
            if(i < sideLength && j < sideLength && i < newSideLength && j < newSideLength) {
                newGrid[i][j] = grid[i][j];
            }
        }
    }
    sideLength = newSideLength;
    grid = newGrid;
}

bool LifeLogic::getState(const size_t& row, const size_t& column) const {
    return grid[row][column];
}

void LifeLogic::setState(const size_t& row, const size_t& column, const bool state) {
    grid[row][column] = state;
}

size_t LifeLogic::countAliveNeighbours(const size_t row, const size_t column) const {
    size_t counter = 0;
    for(int i = -1; i <= 1; ++i) {
        for(int j = -1; j <= 1; ++j) {
            if(!i && !j) continue;
            size_t rowIndex = (row + i + sideLength) % sideLength;
            size_t colIndex = (column + j + sideLength) % sideLength;
            if(rowIndex < sideLength && colIndex < sideLength && grid[rowIndex][colIndex])
                counter++;
        }
    }
    return counter;
}