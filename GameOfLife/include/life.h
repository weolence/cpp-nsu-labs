#pragma once

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QPainter>
#include <QMouseEvent>
#include <QSlider>

#include "lifeLogic.h"

namespace {
    constexpr size_t basicCellSize = 10;
    constexpr size_t basicGridWidth = 300;
    constexpr size_t basicGridHeight = 300;
}

class GameOfLife : public QWidget {
public:
    GameOfLife(QWidget* parent = nullptr);
private:
    LifeLogic lifeLogic;
    size_t cellSize = basicCellSize;
    QTimer* timer;
    QWidget* gridWidget;
    size_t gridAW = basicGridWidth;
    size_t gridAH = basicGridHeight;
    QSlider* slider;

    size_t countAliveNeighbours(size_t& row, size_t& column);
    void mousePressEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void resizeGrid();
    void increaseScale();
    void decreaseScale();
    void resetGrid();
    void startTimer();
    void stopTimer();
    void updateGrid();
};