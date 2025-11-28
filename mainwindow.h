#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

class QPushButton;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void handleTileClick();
    void newGame();

private:
    static const int N = 4;

    int board[N][N];
    int emptyRow;
    int emptyCol;

    QVector<QVector<QPushButton*>> buttons;
    QLabel *statusLabel;
    int moveCount;

    void setupUi();
    void initBoard();
    void shuffleBoard();
    bool isSolvable(const QVector<int> &values) const;
    int countInversions(const QVector<int> &values) const;
    void updateUi();
    bool isSolved() const;
    bool isAdjacent(int r, int c) const;
    void tryMove(int r, int c);
    void updateStatusLabel();
};

#endif
