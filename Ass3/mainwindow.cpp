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
#include "numericalwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFont>
#include <QTimer>
#include <QDir>
#include <QFile>
#include <QCoreApplication>
#include <QSizePolicy>
#include <QSignalBlocker>
#include <algorithm>

// ===== Theme colors: change them here only =====
// Background E8EEF3, cells FAFBFC, border A9BCCB, buttons 8FA9BE, text 2C3E50
static const char* kCellStyle =
    "QPushButton { background-color: #FAFBFC; color: #2C3E50; "
    "border: 2px solid #A9BCCB; border-radius: 8px; } "
    "QPushButton:hover { background-color: #E4ECF2; }";

static const char* kSelectedStyle =
    "QPushButton { background-color: #FFF3B0; color: #2C3E50; "
    "border: 2px solid #A9BCCB; border-radius: 8px; }";

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("FCAI Board Games");

    // Soft slate background, dark slate text, calm buttons and dropdowns
    setStyleSheet(
        "QMainWindow, QWidget#central { background-color: #E8EEF3; } "
        "QLabel { color: #2C3E50; font-size: 14px; } "
        "QMessageBox { background-color: #2C3E50; } "
        "QMessageBox QLabel { color: #E8EEF3; } "
        "QComboBox { background-color: #FAFBFC; color: #2C3E50; "
        "border: 1px solid #A9BCCB; border-radius: 6px; padding: 4px; } "
        "QComboBox QAbstractItemView { background-color: #FAFBFC; color: #2C3E50; "
        "selection-background-color: #A9BCCB; selection-color: #2C3E50; } "
        "QPushButton#actionBtn { background-color: #8FA9BE; color: #FFFFFF; "
        "border-radius: 8px; padding: 8px; font-weight: bold; } "
        "QPushButton#actionBtn:hover { background-color: #7A95AB; }"
        );

    // A normal desktop-sized window that the user can freely resize / zoom / full-screen
    resize(620, 780);
    setMinimumSize(460, 620);

    locateDictionary(); // must happen before any Word game is created
    buildGameList();

    QWidget* central = new QWidget(this);
    central->setObjectName("central");
    setCentralWidget(central);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    // Top controls: a narrow, centered panel so the labels, dropdowns and button stay close together
    QWidget* controlsPanel = new QWidget();
    controlsPanel->setFixedWidth(400); // change this number to make the top area wider / narrower
    QVBoxLayout* panelLayout = new QVBoxLayout(controlsPanel);
    panelLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(controlsPanel, 0, Qt::AlignHCenter);

    const int kLabelWidth = 90; // same label width on every row so the dropdowns line up

    // Game selector
    QHBoxLayout* gameRow = new QHBoxLayout();
    QLabel* gameLabel = new QLabel("Game:");
    gameLabel->setFixedWidth(kLabelWidth);
    gameRow->addWidget(gameLabel);
    gameBox = new QComboBox();
    for (const GameInfo& g : games)
        gameBox->addItem(QString::fromUtf8(g.name));
    gameBox->addItem("Numerical Tic-Tac-Toe");   // not in `games`, it opens its own window
    gameBox->setProperty("lastGame", 0);          // remembers the last real game
    gameRow->addWidget(gameBox, 1);
    panelLayout->addLayout(gameRow);

    // Player type selectors (the labels change with the game)
    QHBoxLayout* xRow = new QHBoxLayout();
    xLabel = new QLabel("Player X:");
    xLabel->setFixedWidth(kLabelWidth);
    xRow->addWidget(xLabel);
    playerXType = new QComboBox();
    xRow->addWidget(playerXType, 1);
    panelLayout->addLayout(xRow);

    QHBoxLayout* oRow = new QHBoxLayout();
    oLabel = new QLabel("Player O:");
    oLabel->setFixedWidth(kLabelWidth);
    oRow->addWidget(oLabel);
    playerOType = new QComboBox();
    oRow->addWidget(playerOType, 1);
    panelLayout->addLayout(oRow);

    // Letter picker (only shown for games where the human chooses a letter)
    letterRow = new QWidget();
    QHBoxLayout* letterLayout = new QHBoxLayout(letterRow);
    letterLayout->setContentsMargins(0, 0, 0, 0);
    QLabel* letterLabel = new QLabel("Your letter:");
    letterLabel->setFixedWidth(kLabelWidth);
    letterLayout->addWidget(letterLabel);
    letterBox = new QComboBox();
    letterLayout->addWidget(letterBox, 1);
    panelLayout->addWidget(letterRow);

    // Start button
    QPushButton* startBtn = new QPushButton("Start New Game");
    startBtn->setObjectName("actionBtn");
    panelLayout->addWidget(startBtn);
    connect(startBtn, &QPushButton::clicked, this, &MainWindow::startGame);

    // (The old "Open Numerical Tic-Tac-Toe" button was removed: it is now an item in the Game dropdown.)

    // Status label
    statusLabel = new QLabel("");
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #2C3E50; }");
    mainLayout->addWidget(statusLabel);

    // SUS score label (only visible while the SUS game is selected; updateScreen() fills it)
    QLabel* scoreLabel = new QLabel("");
    scoreLabel->setObjectName("scoreLabel");
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setStyleSheet("QLabel { font-size: 15px; font-weight: bold; color: #2C3E50; }");
    scoreLabel->setVisible(false);
    mainLayout->addWidget(scoreLabel);

    // Board area: it takes ALL the remaining space (stretch = 1).
    // The board is a square widget placed in the middle of it (see updateBoardGeometry),
    // so the cells stay square and grow together with the window.
    boardHolder = new QWidget();
    boardHolder->setMinimumSize(300, 300);
    boardHolder->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    boardHolder->installEventFilter(this);
    mainLayout->addWidget(boardHolder, 1);

    boardWidget = new QWidget(boardHolder);
    grid = new QGridLayout(boardWidget);
    grid->setSpacing(4);
    grid->setContentsMargins(0, 0, 0, 0);

    // Connect after everything exists, so it doesn't fire too early
    connect(gameBox, &QComboBox::currentIndexChanged, this, [this](int idx) {
        // The last item is Numerical: open its window, then put the dropdown back
        // on the previous game so the main board stays valid.
        if (idx == (int)games.size()) {
            if (!numericalWindow) numericalWindow = new NumericalWindow();
            numericalWindow->show();
            numericalWindow->raise();

            QSignalBlocker blocker(gameBox); // don't trigger onGameChanged while reverting
            gameBox->setCurrentIndex(gameBox->property("lastGame").toInt());
            return;
        }

        gameBox->setProperty("lastGame", idx);
        onGameChanged();
    });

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

    // 5x5: the game ends after 24 moves, and whoever has more 3-in-a-rows wins.
    // The minimax player uses alpha-beta and a limited depth, so it is fast enough.
    {
        auto& g = add("5 x 5 Tic-Tac-Toe", 5, 5,
                      []() { return std::make_shared<FiveByFive_TTT>(); },
                      [](const std::string& n, char s) { return std::make_shared<FiveByFiveMinimaxPlayer>(n, s); });
        g.endAfterMoves = 24; // the GUI shows the result itself when 24 moves are played
    }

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
        // The engine only checks if the player who just moved won. Player S makes the 9th move,
        // so a win for U is never noticed by the engine. The GUI ends the game at 9 moves instead.
        g.endAfterMoves = 9;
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
    {
        auto& g = add("Pyramid Tic-Tac-Toe", 3, 5,
                      []() { return std::make_shared<PyramidBoard>(); },
                      [](const std::string& n, char s) { return std::make_shared<PyramidMinimaxPlayer>(n, s); });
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

    // Forget the stretch values of the previous game
    for (int i = 0; i < 16; ++i) {
        grid->setRowStretch(i, 0);
        grid->setColumnStretch(i, 0);
    }

    const GameInfo& info = games[gameBox->currentIndex()];

    // A diamond needs a bigger grid on screen (2n-1) because the matrix is rotated
    gridR = info.diamond ? 2 * info.rows - 1 : info.rows;
    gridC = info.diamond ? 2 * info.cols - 1 : info.cols;

    // Every row and column gets the same share of the space, so all cells have the same size
    for (int i = 0; i < gridR; ++i) grid->setRowStretch(i, 1);
    for (int i = 0; i < gridC; ++i) grid->setColumnStretch(i, 1);

    QFont font;
    font.setBold(true);
    font.setPixelSize(32); // temporary: updateBoardGeometry() sets the real size

    cells.resize(info.rows);
    for (int r = 0; r < info.rows; ++r) {
        cells[r].resize(info.cols);
        for (int c = 0; c < info.cols; ++c) {
            QPushButton* b = new QPushButton(" ");
            b->setFont(font);
            b->setStyleSheet(kCellStyle); // slate theme for the cell

            // No fixed size: the button grows and shrinks with the board.
            QSizePolicy sp(QSizePolicy::Expanding, QSizePolicy::Expanding);
            sp.setRetainSizeWhenHidden(true); // hidden Pyramid cells keep their place
            b->setSizePolicy(sp);
            b->setMinimumSize(10, 10);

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

    // Fit the new board to the free area (now, and once more after the layout settled)
    updateBoardGeometry();
    QTimer::singleShot(0, this, [this]() { updateBoardGeometry(); });
}

// Makes the board a centered square-celled grid that fills the free area,
// and scales the letters with the cell size. Runs whenever the area changes size.
void MainWindow::updateBoardGeometry() {
    if (!boardHolder || !boardWidget || !grid || cells.isEmpty()) return;

    const int w = boardHolder->width();
    const int h = boardHolder->height();
    if (w <= 0 || h <= 0) return;

    const int gap = grid->spacing();
    int side = std::min((w - gap * (gridC - 1)) / gridC,
                        (h - gap * (gridR - 1)) / gridR);
    side = std::max(side, 20);

    const int bw = side * gridC + gap * (gridC - 1);
    const int bh = side * gridR + gap * (gridR - 1);
    boardWidget->setGeometry((w - bw) / 2, (h - bh) / 2, bw, bh);

    // Letters are about 45% of the cell size
    QFont font;
    font.setBold(true);
    font.setPixelSize(std::max(10, int(side * 0.45)));
    for (auto& row : cells)
        for (QPushButton* b : row)
            b->setFont(font);
}

bool MainWindow::eventFilter(QObject* obj, QEvent* ev) {
    if (obj == boardHolder && ev->type() == QEvent::Resize)
        updateBoardGeometry();
    return QMainWindow::eventFilter(obj, ev);
}

// Remove the highlight from the selected piece (sliding games)
void MainWindow::clearSelection() {
    if (selR >= 0 && selR < cells.size() && selC >= 0 && selC < cells[selR].size())
        cells[selR][selC]->setStyleSheet(kCellStyle);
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
    guiOver = false;

    auto board = info.makeBoard();
    auto p1 = makePlayer(playerXType->currentIndex(), info.label1, info.sym1);
    auto p2 = makePlayer(playerOType->currentIndex(), info.label2, info.sym2);

    // SUS score bookkeeping (kept as window properties): reset for the new game
    setProperty("susS", 0);
    setProperty("susU", 0);
    setProperty("susPrevTotal", 0);
    setProperty("susTurnSym", 0);

    ++gameId; // makes any old AI timer stop
    // nullptr for UI because Qt handles the screen
    game = std::make_unique<bgf::GameEngine<char>>(
        board, std::array<std::shared_ptr<bgf::Player<char>>, 2>{ p1, p2 }, nullptr);

    updateScreen();
    runAiTurns(); // in case the first player is a computer, it plays first
}

void MainWindow::onCellClicked(int row, int col) {
    if (!game || guiOver || game->get_status() != bgf::GameStatus::IN_PROGRESS) return;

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
            cells[row][col]->setStyleSheet(kSelectedStyle);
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
    if (!game || guiOver || game->get_status() != bgf::GameStatus::IN_PROGRESS) return;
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
    const bool engineOver = (game->get_status() != bgf::GameStatus::IN_PROGRESS);

    // Some games (5x5) end after a fixed number of moves. If the engine did not stop the game
    // by itself, the GUI stops it here and works out the result from the board.
    if (!engineOver && !guiOver && info.endAfterMoves > 0 &&
        game->get_board().get_n_moves() >= info.endAfterMoves) {
        guiOver = true;
    }

    const bool isOver = engineOver || guiOver;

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

    // SUS: count every S-U-S line on the board. A newly completed SUS is a point for the player
    // who just moved (the player whose turn it was at the previous call of updateScreen).
    if (QLabel* scoreLabel = findChild<QLabel*>("scoreLabel")) {
        const bool isSUS = (info.sym1 == 'S' && info.sym2 == 'U');
        scoreLabel->setVisible(isSUS);
        if (isSUS) {
            const auto m = game->get_board().get_display_matrix();
            const int R = (int)m.size();
            int total = 0;
            const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
            for (int r = 0; r < R; ++r) {
                for (int c = 0; c < (int)m[r].size(); ++c) {
                    if (m[r][c] != 'U') continue;
                    for (const auto& d : dirs) {
                        int r1 = r - d[0], c1 = c - d[1];
                        int r2 = r + d[0], c2 = c + d[1];
                        if (r1 < 0 || r2 < 0 || r1 >= R || r2 >= R) continue;
                        if (c1 < 0 || c2 < 0 || c1 >= (int)m[r1].size() || c2 >= (int)m[r2].size()) continue;
                        if (m[r1][c1] == 'S' && m[r2][c2] == 'S') ++total;
                    }
                }
            }

            const int prevTotal = property("susPrevTotal").toInt();
            const char mover = (char)property("susTurnSym").toInt(); // 0 = no move yet
            if (total > prevTotal && mover != 0) {
                const char* key = (mover == 'S') ? "susS" : "susU";
                setProperty(key, property(key).toInt() + (total - prevTotal));
            }
            setProperty("susPrevTotal", total);
            setProperty("susTurnSym", (int)game->get_current_player().get_symbol());

            scoreLabel->setText(QString("Score  -  S: %1    U: %2")
                                    .arg(property("susS").toInt())
                                    .arg(property("susU").toInt()));
        }
    }

    if (isOver) {
        QString msg;
        if (engineOver) {
            msg = QString::fromStdString(game->get_status_message());
        } else {
            // The GUI ended the game: ask the board who won (is_win checks the player it is given)
            const bgf::Board<char>& b = game->get_board();
            bgf::Player<char> first(info.label1, info.sym1, bgf::PlayerType::HUMAN);
            bgf::Player<char> second(info.label2, info.sym2, bgf::PlayerType::HUMAN);

            if (b.is_win(first))
                msg = QString::fromUtf8(info.label1) + " wins!";
            else if (b.is_win(second))
                msg = QString::fromUtf8(info.label2) + " wins!";
            else
                msg = "It's a draw!";
        }
        statusLabel->setText(msg);
        QMessageBox::information(this, "Game Over", msg);
    } else {
        statusLabel->setText("Turn: " + QString::fromStdString(game->get_current_player().get_name()));
    }
}