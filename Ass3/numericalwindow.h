#pragma once

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QGridLayout>
#include <QEvent>
#include <memory>
#include <array>

#include "BoardGame_Framework.h"

// A separate window for Numerical Tic-Tac-Toe, because its board uses int, not char
class NumericalWindow : public QWidget {
    Q_OBJECT

public:
    explicit NumericalWindow(QWidget *parent = nullptr);

protected:
    // Re-fits the board every time its area changes size
    bool eventFilter(QObject* obj, QEvent* ev) override;

private:
    void startGame();
    void onCellClicked(int row, int col);
    void runAiTurns();
    void updateScreen();
    void refreshNumberChoices();
    void updateBoardGeometry();
    std::shared_ptr<bgf::Player<int>> makePlayer(int typeIndex, const std::string& name, int symbol);

    QComboBox* oddType;    // first player: odd numbers (symbol 1)
    QComboBox* evenType;   // second player: even numbers (symbol 0)
    QComboBox* numberBox;  // the number a human will place
    QLabel* statusLabel;
    QPushButton* cells[3][3];

    QWidget* boardHolder = nullptr; // free area under the status label
    QWidget* boardWidget = nullptr; // the square board, centered inside boardHolder
    QGridLayout* grid = nullptr;

    std::unique_ptr<bgf::GameEngine<int>> game;
    int gameId = 0;        // changes every new game, so old AI timers stop
};