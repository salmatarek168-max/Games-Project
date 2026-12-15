#include "mainwindow.h"

#include "XO_Game.h"
#include "Misere_Tic_Tac_Toe.h"
#include "FiveByFive_TTT.h"
#include "word_TicTacToe.h"
#include "Obstacles_Tic_Tac_Toe.h"
#include "SUS_TTT.h"
#include "FourByFour_Tic_Tac_Toe.h"
#include "FourInARow_TTT.h"
#include "Pyramid_Tic_Tac_Toe.h"
#include "Infinity_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "Memory_Tic_Tac_Toe.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFont>
#include <QTimer>
#include <QDir>
#include <QFile>
#include <QCoreApplication>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("FCAI Board Games");
    locateDictionary(); // must happen before any Word game is created
    buildGameList();

    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    // Game selector
    QHBoxLayout* gameRow = new QHBoxLayout();
    gameRow->addWidget(new QLabel("Game:"));
    gameBox = new QComboBox();
    for (const GameInfo& g : games)
        gameBox->addItem(QString::fromUtf8(g.name));
    gameRow->addWidget(gameBox);
    mainLayout->addLayout(gameRow);

    // Player type selectors (the labels change with the game)
    QHBoxLayout* xRow = new QHBoxLayout();
    xLabel = new QLabel("Player X:");
    xRow->addWidget(xLabel);
    playerXType = new QComboBox();
    xRow->addWidget(playerXType);
    mainLayout->addLayout(xRow);

    QHBoxLayout* oRow = new QHBoxLayout();
    oLabel = new QLabel("Player O:");
    oRow->addWidget(oLabel);
    playerOType = new QComboBox();
    oRow->addWidget(playerOType);
    mainLayout->addLayout(oRow);

    // Letter picker (only shown for games where the human chooses a letter)
    letterRow = new QWidget();
    QHBoxLayout* letterLayout = new QHBoxLayout(letterRow);
    letterLayout->setContentsMargins(0, 0, 0, 0);
    letterLayout->addWidget(new QLabel("Your letter:"));
    letterBox = new QComboBox();
    letterLayout->addWidget(letterBox);
    mainLayout->addWidget(letterRow);

    // Start button
    QPushButton* startBtn = new QPushButton("Start New Game");
    mainLayout->addWidget(startBtn);
    connect(startBtn, &QPushButton::clicked, this, &MainWindow::startGame);

    // Status label
    statusLabel = new QLabel("");
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);

    // Board grid (filled by rebuildGrid)
    grid = new QGridLayout();
    mainLayout->addLayout(grid);

    // Connect after everything exists, so it doesn't fire too early
    connect(gameBox, &QComboBox::currentIndexChanged, this, [this](int) { onGameChanged(); });

    onGameChanged(); // set up the first game
}

// One entry per game. To add a new game later, add one entry here.
void MainWindow::buildGameList() {
    games.clear();

    // Helper: adds a game and returns it, so we can set extra options on it
    auto add = [this](const char* name, int rows, int cols, auto makeBoard, auto makeAI) -> GameInfo& {
        GameInfo g;
        g.name = name;
        g.rows = rows;
        g.cols = cols;
        g.makeBoard = makeBoard;
        g.makeAI = makeAI;
        games.push_back(g);
        return games.back();
    };

    add("Classic X-O (3x3)", 3, 3,
        []() { return std::make_shared<XOBoard>(); },
        [](const std::string& n, char s) { return std::make_shared<XOMinimaxPlayer>(n, s); });

    add("Misere Tic-Tac-Toe", 3, 3,
        []() { return std::make_shared<Misere_Tic_Tac_ToeBoard>(); },
        [](const std::string& n, char s) { return std::make_shared<Misere_Tic_Tac_ToeMinimaxPlayer>(n, s); });

    // No Smart AI here: its minimax would search ~24 moves deep and freeze the window
    add("5 x 5 Tic-Tac-Toe", 5, 5,
        []() { return std::make_shared<FiveByFive_TTT>(); },
        nullptr);

    // Word: the human also picks a letter, and the game reads dic.txt
    {
        auto& g = add("Word Tic-Tac-Toe", 3, 3,
                      []() { return std::make_shared<word_board>(); },
                      [](const std::string& n, char s) { return std::make_shared<wordMinimaxPlayer>(n, s); });
        g.letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        g.needsDictionary = true;
    }

    // No Smart AI class exists for Obstacles
    add("Obstacles Tic-Tac-Toe (6x6)", 6, 6,
        []() { return std::make_shared<ObstaclesBoard>(); },
        nullptr);

    // SUS: the first player always places S, the second always places U
    {
        auto& g = add("SUS", 3, 3,
                      []() { return std::make_shared<SUSBoard>(); },
                      [](const std::string& n, char s) { return std::make_shared<SUSMinimaxPlayer>(n, s); });
        g.sym1 = 'S';
        g.sym2 = 'U';
        g.label1 = "Player S";
        g.label2 = "Player U";
    }

    // 4x4: pieces move, so a move needs two clicks
    {
        auto& g = add("4 x 4 Tic-Tac-Toe", 4, 4,
                      []() { return std::make_shared<FourByFourBoard>(); },
                      [](const std::string& n, char s) { return std::make_shared<FourByFourMinimaxPlayer>(n, s); });
        g.sliding = true;
    }

    // Four-in-a-row: 6 rows x 7 columns, a move = choose a column
    {
        auto& g = add("Four-in-a-row", 6, 7,
                      []() { return std::make_shared<Connect4Board>(); },
                      [](const std::string& n, char s) { return std::make_shared<Connect4MinimaxPlayer>(n, s); });
        g.columnOnly = true;
    }

    // Pyramid: 3x5 matrix, the '#' cells are not part of the pyramid so they are hidden
    // (no Smart AI class exists for Pyramid)
    {
        auto& g = add("Pyramid Tic-Tac-Toe", 3, 5,
                      []() { return std::make_shared<PyramidBoard>(); },
                      nullptr);
        g.hideBlocked = true;
    }

    // Infinity: nothing special for the GUI, the oldest mark disappears by itself
    add("Infinity Tic-Tac-Toe", 3, 3,
        []() { return std::make_shared<InfinityBoard>(); },
        [](const std::string& n, char s) { return std::make_shared<InfinityMinimaxPlayer>(n, s); });

    // Diamond: the 5x5 matrix is drawn rotated 45 degrees
    {
        auto& g = add("Diamond Tic-Tac-Toe", 5, 5,
                      []() { return std::make_shared<Diamond_Tic_Tac_ToeBoard>(); },
                      [](const std::string& n, char s) { return std::make_shared<Diamond_Tic_Tac_ToeMinimaxPlayer>(n, s); });
        g.diamond = true;
    }

    // Memory: the board already returns '*' in get_display_matrix(), so the GUI just shows it
    // (no Smart AI class exists for Memory)
    {
        auto& g = add("Memory Tic-Tac-Toe", 3, 3,
                      []() { return std::make_shared<MemoryBoard>(); },
                      nullptr);
        g.revealAtEnd = true; // delete this line if you never want the symbols revealed
    }
}

// The Word game opens "dic.txt" from the current folder.
// Search upward from the app's folder until we find it, and make that folder current.
void MainWindow::locateDictionary() {
    QDir dir(QCoreApplication::applicationDirPath());
    for (int i = 0; i < 8; ++i) {
        if (dir.exists("dic.txt")) {
            QDir::setCurrent(dir.absolutePath());
            return;
        }
        if (!dir.cdUp()) break;
    }
}

// Fill the player-type dropdowns (Smart AI only if the game has one)
void MainWindow::fillPlayerTypes() {
    const GameInfo& info = games[gameBox->currentIndex()];
    QStringList types = { "Human", "Random Computer" };
    if (info.makeAI) types << "Smart AI";

    playerXType->clear();
    playerXType->addItems(types);
    playerOType->clear();
    playerOType->addItems(types);
}

// Fill the letter picker, or hide it for games that don't need it
void MainWindow::fillLetters() {
    const GameInfo& info = games[gameBox->currentIndex()];
    letterBox->clear();

    if (info.letters) {
        for (const char* p = info.letters; *p; ++p)
            letterBox->addItem(QString(QChar(*p)));
        letterRow->setVisible(true);
    } else {
        letterRow->setVisible(false);
    }
}

// Delete the old buttons and create a new grid with the size of the selected game
void MainWindow::rebuildGrid() {
    for (auto& row : cells) {
        for (QPushButton* b : row) {
            grid->removeWidget(b);
            b->hide();
            b->deleteLater();
        }
    }
    cells.clear();
    selR = selC = -1;

    const GameInfo& info = games[gameBox->currentIndex()];

    // A diamond needs a bigger grid on screen (2n-1) because the matrix is rotated
    int gridRows = info.diamond ? 2 * info.rows - 1 : info.rows;
    int gridCols = info.diamond ? 2 * info.cols - 1 : info.cols;
    int dim = std::max(gridRows, gridCols);

    int size = (dim <= 3) ? 100 : (dim <= 5 ? 70 : (dim <= 7 ? 60 : 46));
    int pt   = (dim <= 3) ? 36  : (dim <= 5 ? 22 : (dim <= 7 ? 18 : 14));

    QFont font;
    font.setPointSize(pt);
    font.setBold(true);

    cells.resize(info.rows);
    for (int r = 0; r < info.rows; ++r) {
        cells[r].resize(info.cols);
        for (int c = 0; c < info.cols; ++c) {
            QPushButton* b = new QPushButton(" ");
            b->setFont(font);
            b->setFixedSize(size, size);

            // Normal games: cell (r, c) goes at row r, column c.
            // Diamond: the same cell goes at row r+c, column r-c+(n-1), which rotates the board.
            if (info.diamond)
                grid->addWidget(b, r + c, r - c + (info.rows - 1));
            else
                grid->addWidget(b, r, c);

            cells[r][c] = b;

            connect(b, &QPushButton::clicked, this, [this, r, c]() {
                onCellClicked(r, c);
            });
        }
    }

    // Shrink or grow the window to fit the new grid
    QTimer::singleShot(0, this, [this]() { adjustSize(); });
}

// Remove the highlight from the selected piece (sliding games)
void MainWindow::clearSelection() {
    if (selR >= 0 && selR < cells.size() && selC >= 0 && selC < cells[selR].size())
        cells[selR][selC]->setStyleSheet("");
    selR = selC = -1;
}

void MainWindow::onGameChanged() {
    const GameInfo& info = games[gameBox->currentIndex()];

    xLabel->setText(QString::fromUtf8(info.label1) + ":");
    oLabel->setText(QString::fromUtf8(info.label2) + ":");

    fillPlayerTypes();
    fillLetters();
    rebuildGrid();

    if (info.needsDictionary && !QFile::exists("dic.txt")) {
        QMessageBox::warning(this, "dic.txt not found",
                             "The Word game could not find dic.txt, so no word will ever be accepted.\n\n"
                             "Put dic.txt in the project folder next to CMakeLists.txt, "
                             "run CMake again (Build > Run CMake), then restart the app.");
    }

    startGame();
}

// 0 = Human, 1 = Random, 2 = Smart AI
std::shared_ptr<bgf::Player<char>> MainWindow::makePlayer(int typeIndex, const std::string& name, char symbol) {
    const GameInfo& info = games[gameBox->currentIndex()];
    if (typeIndex == 1)
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    if (typeIndex == 2 && info.makeAI)
        return info.makeAI(name, symbol);
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

void MainWindow::startGame() {
    const GameInfo& info = games[gameBox->currentIndex()];

    clearSelection();

    auto board = info.makeBoard();
    auto p1 = makePlayer(playerXType->currentIndex(), info.label1, info.sym1);
    auto p2 = makePlayer(playerOType->currentIndex(), info.label2, info.sym2);

    ++gameId; // makes any old AI timer stop
    // nullptr for UI because Qt handles the screen
    game = std::make_unique<bgf::GameEngine<char>>(
        board, std::array<std::shared_ptr<bgf::Player<char>>, 2>{ p1, p2 }, nullptr);

    updateScreen();
    runAiTurns(); // in case the first player is a computer, it plays first
}

void MainWindow::onCellClicked(int row, int col) {
    if (!game || game->get_status() != bgf::GameStatus::IN_PROGRESS) return;

    // Ignore clicks on a computer's turn
    if (game->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

    const GameInfo& info = games[gameBox->currentIndex()];
    char sym = game->get_current_player().get_symbol();

    // Sliding games (4x4): first click = pick your piece, second click = where it goes
    if (info.sliding) {
        const auto matrix = game->get_board().get_display_matrix();

        if (matrix[row][col] == sym) { // clicked one of my own pieces: select it
            clearSelection();
            selR = row;
            selC = col;
            cells[row][col]->setStyleSheet("QPushButton { background-color: #ffd966; color: black; }");
            statusLabel->setText("Now click an empty cell next to it");
            return;
        }
        if (selR < 0) {
            statusLabel->setText("First click one of your own pieces");
            return;
        }

        bgf::Move<char> move(row, col, sym, selR, selC); // (to, symbol, from)
        clearSelection();
        if (game->submit_move(move)) {
            updateScreen();
            runAiTurns();
        } else {
            statusLabel->setText("Invalid move: go one step up, down, left or right into an empty cell");
        }
        return;
    }

    // Column games (Four-in-a-row): only the column matters, the board drops the piece to the lowest empty cell
    if (info.columnOnly) {
        if (game->submit_move(bgf::Move<char>(0, col, sym))) {
            updateScreen();
            runAiTurns();
        } else {
            statusLabel->setText("This column is full, choose another one");
        }
        return;
    }

    // Normal games: the move uses the player's symbol.
    // In Word, it uses the letter picked in the letter box.
    if (info.letters && letterBox->count() > 0)
        sym = letterBox->currentText().at(0).toLatin1();

    if (game->submit_move(bgf::Move<char>(row, col, sym))) {
        updateScreen();
        runAiTurns();
    } else {
        statusLabel->setText("Invalid move: that cell is not available");
    }
}

// Computer players play one move at a time, with a short pause so you can watch
void MainWindow::runAiTurns() {
    if (!game || game->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (game->get_current_player().get_type() == bgf::PlayerType::HUMAN) return;

    int myId = gameId;
    QTimer::singleShot(500, this, [this, myId]() {
        if (myId != gameId) return; // a new game started, so stop this one

        // A computer may pick a cell the board refuses (like an obstacle), so try again a few times
        bool played = false;
        for (int attempt = 0; attempt < 50 && !played; ++attempt)
            played = game->step_ai();

        if (played) {
            updateScreen();
            runAiTurns();
        }
    });
}

// Redraw all buttons and the status label from the framework's board
void MainWindow::updateScreen() {
    const GameInfo& info = games[gameBox->currentIndex()];
    bool isOver = (game->get_status() != bgf::GameStatus::IN_PROGRESS);

    // Memory: while playing show the hidden board, when the game ends show the real symbols
    std::vector<std::vector<char>> matrix = (isOver && info.revealAtEnd)
                                                ? game->get_board().get_board_matrix()
                                                : game->get_board().get_display_matrix();

    for (int r = 0; r < (int)matrix.size(); ++r) {
        for (int c = 0; c < (int)matrix[r].size(); ++c) {
            cells[r][c]->setText(QString(QChar(matrix[r][c])));

            // Pyramid: hide the '#' cells so only the pyramid shape is visible
            if (info.hideBlocked)
                cells[r][c]->setVisible(matrix[r][c] != '#');
        }
    }

    if (isOver) {
        QString msg = QString::fromStdString(game->get_status_message());
        statusLabel->setText(msg);
        QMessageBox::information(this, "Game Over", msg);
    } else {
        statusLabel->setText("Turn: " + QString::fromStdString(game->get_current_player().get_name()));
    }
}