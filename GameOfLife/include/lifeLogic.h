#pragma once

#include <vector>

namespace {
    constexpr size_t basicLength = 60;
}

class LifeLogic {
public:
    LifeLogic();
    LifeLogic(const LifeLogic&) = delete;
    LifeLogic(LifeLogic&&) = delete;
    ~LifeLogic() = default;

    LifeLogic& operator=(const LifeLogic& other) = delete;
    LifeLogic& operator=(LifeLogic&& other) = delete;

    size_t getSideLength() const;
    void updateGrid();
    void resetGrid();
    void resizeGrid(const size_t newSideLength);
    bool getState(const size_t& row, const size_t& column) const;
    void setState(const size_t& row, const size_t& column, bool state);
    size_t countAliveNeighbours(const size_t row, const size_t column) const;
private:
    std::vector<std::vector<bool>> grid;
    size_t sideLength = basicLength;
};