#include "../include/life.h"

namespace {
    constexpr size_t spaceForButtons = 280;
    constexpr size_t scale = basicCellSize / 5;
    constexpr size_t basicWindowLength = 70;
}

// Public section
GameOfLife::GameOfLife(QWidget* parent) : QWidget(parent) {
    // WINDOW SECTION
    setWindowTitle("Game of life");
    const size_t sideLength = basicWindowLength;
    setFixedSize(sideLength * cellSize, sideLength * cellSize + spaceForButtons);
    setWindowFlag(Qt::WindowTitleHint);

    // SETTING WIDGETS SECTION
    gridWidget = new QWidget(this);
    gridWidget->setGeometry(0, 0, gridAW, gridAH);

    QVBoxLayout* buttonLayout = new QVBoxLayout();

    QPushButton* resetButton = new QPushButton("reset", this);
    QPushButton* nextButton = new QPushButton("next", this);
    QPushButton* startButton = new QPushButton("start", this);
    QPushButton* stopButton = new QPushButton("stop", this);
    QPushButton* plusScaleButton = new QPushButton("+", this);
    QPushButton* minusScaleButton = new QPushButton("-", this);

    slider = new QSlider(Qt::Horizontal, this);
    slider->setMinimum(0);
    slider->setMaximum(basicWindowLength);
    slider->setValue(basicLength);

    buttonLayout->addWidget(nextButton);
    buttonLayout->addWidget(resetButton);
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);
    buttonLayout->addWidget(plusScaleButton);
    buttonLayout->addWidget(minusScaleButton);

    QVBoxLayout* mainLayout = new QVBoxLayout();
    mainLayout->addWidget(gridWidget, 0, Qt::AlignCenter);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(slider);
    setLayout(mainLayout);

    // CONNECT SECTION
    connect(resetButton, &QPushButton::clicked, this, &GameOfLife::resetGrid);
    connect(nextButton, &QPushButton::clicked, this, &GameOfLife::updateGrid);
    connect(startButton, &QPushButton::clicked, this, &GameOfLife::startTimer);
    connect(stopButton, &QPushButton::clicked, this, &GameOfLife::stopTimer);
    connect(plusScaleButton, &QPushButton::clicked, this, &GameOfLife::increaseScale);
    connect(minusScaleButton, &QPushButton::clicked, this, &GameOfLife::decreaseScale);
    connect(slider, &QSlider::valueChanged, this, &GameOfLife::resizeGrid);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &GameOfLife::updateGrid);
}

// Private section
size_t GameOfLife::countAliveNeighbours(size_t& row, size_t& column) {
    return lifeLogic.countAliveNeighbours(row, column);
}

void GameOfLife::mousePressEvent(QMouseEvent* event) {
    size_t x = event->position().toPoint().x() / cellSize;
    size_t y = event->position().toPoint().y() / cellSize;

    const size_t sideLength = lifeLogic.getSideLength();
    if(x < sideLength && y < sideLength) {
        lifeLogic.setState(y, x, !lifeLogic.getState(y, x));
        update();
    }
}

void GameOfLife::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setPen(QPen(Qt::black, 1));
    
    const size_t sideLength = lifeLogic.getSideLength();
    for (size_t i = 0; i < sideLength; ++i) {
        for (size_t j = 0; j < sideLength; ++j) {
            QRect rect(j * cellSize, i * cellSize, cellSize, cellSize);
            if(lifeLogic.getState(i, j)) {
                painter.fillRect(rect, Qt::black);
            } else {
                painter.fillRect(rect, Qt::white);
            }
            painter.drawRect(rect);
        }
    }
}

void GameOfLife::resizeGrid() {
    int dif = lifeLogic.getSideLength() - slider->value();
    lifeLogic.resizeGrid(static_cast<size_t>(slider->value()));
    gridAW += dif;
    gridAH += dif;
    gridWidget->setGeometry(0, 0, gridAW, gridAH);
    update();
}

void GameOfLife::increaseScale() {
    cellSize += scale;
    update();
}

void GameOfLife::decreaseScale() {
    cellSize -= scale;
    update();
}

void GameOfLife::resetGrid() {
    lifeLogic.resetGrid();
    update();
}

void GameOfLife::updateGrid() {
    lifeLogic.updateGrid();
    update();
}

void GameOfLife::startTimer() {
    timer->start(100);
}

void GameOfLife::stopTimer() {
    timer->stop();
}
