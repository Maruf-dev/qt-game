#include "mainwindow.h"

#include <QWidget>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QRandomGenerator>
#include <QMessageBox>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      emptyRow(3),
      emptyCol(3),
      statusLabel(nullptr),
      moveCount(0)
{
    setupUi();
    newGame();
}

void MainWindow::setupUi()
{

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);


    QHBoxLayout *topLayout = new QHBoxLayout();

    QLabel *titleLabel = new QLabel("15 Puzzle", this);
    QFont f = titleLabel->font();
    f.setPointSize(16);
    f.setBold(true);
    titleLabel->setFont(f);

    QPushButton *newGameButton = new QPushButton("New Game", this);
    connect(newGameButton, &QPushButton::clicked,
            this, &MainWindow::newGame);

    statusLabel = new QLabel(this);

    topLayout->addWidget(titleLabel);
    topLayout->addStretch();
    topLayout->addWidget(newGameButton);
    topLayout->addStretch();
    topLayout->addWidget(statusLabel);

    mainLayout->addLayout(topLayout);

    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(4);

    buttons.resize(N);
    for (int r = 0; r < N; ++r) {
        buttons[r].resize(N);
        for (int c = 0; c < N; ++c) {
            QPushButton *btn = new QPushButton(this);
            btn->setFixedSize(70, 70);
            QFont bf = btn->font();
            bf.setPointSize(14);
            bf.setBold(true);
            btn->setFont(bf);

            connect(btn, &QPushButton::clicked, this, [this, r, c]() {
                tryMove(r, c);
            });

            buttons[r][c] = btn;
            grid->addWidget(btn, r, c);
        }
    }

    mainLayout->addLayout(grid);

    setWindowTitle("15 Puzzle - Qt");
    resize(400, 450);
}

void MainWindow::initBoard()
{

    int value = 1;
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (r == N - 1 && c == N - 1) {
                board[r][c] = 0;
            } else {
                board[r][c] = value++;
            }
        }
    }
    emptyRow = N - 1;
    emptyCol = N - 1;
}

void MainWindow::newGame()
{
    initBoard();
    shuffleBoard();
    moveCount = 0;
    updateUi();
    updateStatusLabel();
}

void MainWindow::shuffleBoard()
{
    QVector<int> values;
    values.reserve(N * N);
    for (int i = 0; i < N * N; ++i) {
        values.append(i);
    }

    do {
        auto rng = QRandomGenerator::global();
        std::shuffle(values.begin(), values.end(), *rng);
    } while (!isSolvable(values));


    for (int index = 0; index < values.size(); ++index) {
        int r = index / N;
        int c = index % N;
        board[r][c] = values[index];
        if (values[index] == 0) {
            emptyRow = r;
            emptyCol = c;
        }
    }

    if (isSolved()) {
        shuffleBoard();
    }
}

bool MainWindow::isSolvable(const QVector<int> &values) const
{

    int inv = countInversions(values);

    const int gridWidth = N;
    int emptyIndex = values.indexOf(0);
    int rowFromTop = emptyIndex / gridWidth;
    int rowFromBottom = gridWidth - rowFromTop;

    if (gridWidth % 2 == 1) {

        return (inv % 2 == 0);
    } else {
        if (rowFromBottom % 2 == 0) {
            return (inv % 2 == 1);
        } else {
            return (inv % 2 == 0);
        }
    }
}

int MainWindow::countInversions(const QVector<int> &values) const
{
    int inv = 0;
    for (int i = 0; i < values.size(); ++i) {
        if (values[i] == 0)
            continue;
        for (int j = i + 1; j < values.size(); ++j) {
            if (values[j] == 0)
                continue;
            if (values[i] > values[j])
                ++inv;
        }
    }
    return inv;
}

void MainWindow::updateUi()
{
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            int val = board[r][c];
            QPushButton *btn = buttons[r][c];

            if (val == 0) {
                btn->setText("");
                btn->setEnabled(false);
                btn->setStyleSheet(
                    "background-color: lightgray; border: 1px solid gray;");
            } else {
                btn->setText(QString::number(val));
                btn->setEnabled(true);
                btn->setStyleSheet(
                    "background-color: white; border: 1px solid gray;");
            }
        }
    }
}

bool MainWindow::isSolved() const
{
    int expected = 1;
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (r == N - 1 && c == N - 1) {

                if (board[r][c] != 0)
                    return false;
            } else {
                if (board[r][c] != expected)
                    return false;
                ++expected;
            }
        }
    }
    return true;
}

bool MainWindow::isAdjacent(int r, int c) const
{
    int dr = std::abs(r - emptyRow);
    int dc = std::abs(c - emptyCol);
    return (dr + dc == 1);
}

void MainWindow::tryMove(int r, int c)
{
    if (!isAdjacent(r, c))
        return;

    std::swap(board[r][c], board[emptyRow][emptyCol]);
    emptyRow = r;
    emptyCol = c;
    ++moveCount;

    updateUi();
    updateStatusLabel();

    if (isSolved()) {
        QMessageBox::information(this, "Congratulations",
                                 "You solved the puzzle in " +
                                 QString::number(moveCount) +
                                 " moves!");
    }
}

void MainWindow::updateStatusLabel()
{
    if (statusLabel) {
        statusLabel->setText(
            QString("Moves: %1").arg(moveCount)
        );
    }
}

void MainWindow::handleTileClick()
{
}
