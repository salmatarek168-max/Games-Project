#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QGridLayout>
#include <QVector>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"

// Describes one game, so the GUI can build any game the same way
struct GameInfo {
    const char* name = "";
    int rows = 3;
    int cols = 3;
    std::function<std::shared_ptr<bgf::Board<char>>()> makeBoard;
    // Empty means: this game has no Smart AI option yet
    std::function<std::shared_ptr<bgf::Player<char>>(const std::string&, char)> makeAI;

    // Letters the human can choose from (Word game). nullptr = the move uses the player's own symbol
    const char* letters = nullptr;
    // True for games that read dic.txt
    bool needsDictionary = false;
    // Symbol and name of the first and second player
    char sym1 = 'X';
    char sym2 = 'O';
    const char* label1 = "Player X";
    const char* label2 = "Player O";

    bool sliding = false;      // a move = click a piece, then click where it goes (4x4)
    bool columnOnly = false;   // a move = choose a column only (Four-in-a-row)
    bool hideBlocked = false;  // hide the '#' cells so the board looks like a pyramid
    bool diamond = false;      // draw the square matrix rotated 45 degrees
    bool revealAtEnd = false;  // show the real hidden symbols when the game ends (Memory)
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onGameChanged();
    void startGame();

private:
    void buildGameList();
    void locateDictionary();
    void fillPlayerTypes();
    void fillLetters();
    void rebuildGrid();
    void clearSelection();
    void onCellClicked(int row, int col);
    void runAiTurns();
    void updateScreen();
    std::shared_ptr<bgf::Player<char>> makePlayer(int typeIndex, const std::string& name, char symbol);

    std::vector<GameInfo> games;
    QComboBox* gameBox;
    QLabel* xLabel;
    QLabel* oLabel;
    QComboBox* playerXType;
    QComboBox* playerOType;
    QWidget* letterRow;
    QComboBox* letterBox;
    QGridLayout* grid;
    QVector<QVector<QPushButton*>> cells;
    QLabel* statusLabel;
    std::unique_ptr<bgf::GameEngine<char>> game;
    int gameId = 0;           // changes every new game, so old AI timers stop
    int selR = -1, selC = -1; // selected piece in sliding games
};