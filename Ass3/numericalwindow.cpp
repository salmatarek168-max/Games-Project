#include "numericalwindow.h"
#include "Numerical_Tic_Tac_Toe.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QFont>
#include <QTimer>
#include <QSizePolicy>
#include <algorithm>

// ===== Same theme as MainWindow =====
// Background E8EEF3, cells FAFBFC, border A9BCCB, buttons 8FA9BE, text 2C3E50
static const char* kCellStyle =
    "QPushButton { background-color: #FAFBFC; color: #2C3E50; "
    "border: 2px solid #A9BCCB; border-radius: 8px; } "
    "QPushButton:hover { background-color: #E4ECF2; }";

NumericalWindow::NumericalWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Numerical Tic-Tac-Toe");
    setObjectName("numWin");
    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet(
        "QWidget#numWin { background-color: #E8EEF3; } "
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

    resize(620, 780);
    setMinimumSize(460, 620);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QStringList types = { "Human", "Random Computer", "Smart AI" };

    // Top controls: a narrow, centered panel so the labels, dropdowns and button stay close together
    QWidget* controlsPanel = new QWidget();
    controlsPanel->setFixedWidth(440); // change this number to make the top area wider / narrower
    QVBoxLayout* panelLayout = new QVBoxLayout(controlsPanel);
    panelLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(controlsPanel, 0, Qt::AlignHCenter);

    const int kLabelWidth = 175; // same label width on every row so the dropdowns line up

    // First player = odd numbers
    QHBoxLayout* oddRow = new QHBoxLayout();
    QLabel* oddLabel = new QLabel("Player odd (1,3,5,7,9):");
    oddLabel->setFixedWidth(kLabelWidth);
    oddRow->addWidget(oddLabel);
    oddType = new QComboBox();
    oddType->addItems(types);
    oddRow->addWidget(oddType, 1);
    panelLayout->addLayout(oddRow);

    // Second player = even numbers
    QHBoxLayout* evenRow = new QHBoxLayout();
    QLabel* evenLabel = new QLabel("Player even (2,4,6,8):");
    evenLabel->setFixedWidth(kLabelWidth);
    evenRow->addWidget(evenLabel);
    evenType = new QComboBox();
    evenType->addItems(types);
    evenRow->addWidget(evenType, 1);
    panelLayout->addLayout(evenRow);

    // The number the human wants to place
    QHBoxLayout* numRow = new QHBoxLayout();
    QLabel* numLabel = new QLabel("Number to place:");
    numLabel->setFixedWidth(kLabelWidth);
    numRow->addWidget(numLabel);
    numberBox = new QComboBox();
    numRow->addWidget(numberBox, 1);
    panelLayout->addLayout(numRow);

    QPushButton* startBtn = new QPushButton("Start New Game");
    startBtn->setObjectName("actionBtn");
    panelLayout->addWidget(startBtn);
    connect(startBtn, &QPushButton::clicked, this, [this]() { startGame(); });

    statusLabel = new QLabel("");
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #2C3E50; }");
    mainLayout->addWidget(statusLabel);

    // Board area: takes ALL the remaining space; the square board sits in the middle of it
    boardHolder = new QWidget();
    boardHolder->setMinimumSize(300, 300);
    boardHolder->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    boardHolder->installEventFilter(this);
    mainLayout->addWidget(boardHolder, 1);

    boardWidget = new QWidget(boardHolder);
    grid = new QGridLayout(boardWidget);
    grid->setSpacing(4);
    grid->setContentsMargins(0, 0, 0, 0);
    for (int i = 0; i < 3; ++i) {
        grid->setRowStretch(i, 1);
        grid->setColumnStretch(i, 1);
    }

    QFont font;
    font.setBold(true);
    font.setPixelSize(32); // temporary: updateBoardGeometry() sets the real size
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            cells[r][c] = new QPushButton(" ");
            cells[r][c]->setFont(font);
            cells[r][c]->setStyleSheet(kCellStyle);
            cells[r][c]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            cells[r][c]->setMinimumSize(10, 10);
            grid->addWidget(cells[r][c], r, c);
            connect(cells[r][c], &QPushButton::clicked, this, [this, r, c]() {
                onCellClicked(r, c);
            });
        }
    }

    startGame();

    updateBoardGeometry();
    QTimer::singleShot(0, this, [this]() { updateBoardGeometry(); });
}

// Makes the board a centered square-celled grid that fills the free area,
// and scales the numbers with the cell size.
void NumericalWindow::updateBoardGeometry() {
    if (!boardHolder || !boardWidget || !grid) return;

    const int w = boardHolder->width();
    const int h = boardHolder->height();
    if (w <= 0 || h <= 0) return;

    const int gap = grid->spacing();
    int side = std::min((w - gap * 2) / 3, (h - gap * 2) / 3);
    side = std::max(side, 20);

    const int bs = side * 3 + gap * 2;
    boardWidget->setGeometry((w - bs) / 2, (h - bs) / 2, bs, bs);

    QFont font;
    font.setBold(true);
    font.setPixelSize(std::max(10, int(side * 0.45)));
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            cells[r][c]->setFont(font);
}

bool NumericalWindow::eventFilter(QObject* obj, QEvent* ev) {
    if (obj == boardHolder && ev->type() == QEvent::Resize)
        updateBoardGeometry();
    return QWidget::eventFilter(obj, ev);
}

// 0 = Human, 1 = Random, 2 = Smart AI
std::shared_ptr<bgf::Player<int>> NumericalWindow::makePlayer(int typeIndex, const std::string& name, int symbol) {
    if (typeIndex == 1)
        return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
    if (typeIndex == 2)
        return std::make_shared<NumericalPlayer>(name, symbol);
    return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
}

void NumericalWindow::startGame() {
    auto board = std::make_shared<Numerical_Tic_Tac_ToeBoard>();
    // symbol 1 = odd player (moves first), symbol 0 = even player
    auto p1 = makePlayer(oddType->currentIndex(), "Player odd", 1);
    auto p2 = makePlayer(evenType->currentIndex(), "Player even", 0);

    ++gameId; // makes any old AI timer stop
    game = std::make_unique<bgf::GameEngine<int>>(
        board, std::array<std::shared_ptr<bgf::Player<int>>, 2>{ p1, p2 }, nullptr);

    updateScreen();
    runAiTurns();
}

// Fill the number box with the numbers the current player may still use
void NumericalWindow::refreshNumberChoices() {
    numberBox->clear();
    if (game->get_status() != bgf::GameStatus::IN_PROGRESS) return;

    int group = game->get_current_player().get_symbol(); // 1 = odd, 0 = even
    const auto matrix = game->get_board().get_display_matrix();

    for (int n = 1; n <= 9; ++n) {
        if (n % 2 != group) continue; // wrong group
        bool used = false;
        for (const auto& row : matrix)
            for (int v : row)
                if (v == n) used = true;
        if (!used) numberBox->addItem(QString::number(n));
    }
}

void NumericalWindow::onCellClicked(int row, int col) {
    if (!game || game->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (game->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;
    if (numberBox->count() == 0) return;

    int number = numberBox->currentText().toInt();

    // The move carries the NUMBER; the board checks odd/even and that the number is unused
    if (game->submit_move(bgf::Move<int>(row, col, number))) {
        updateScreen();
        runAiTurns();
    } else {
        statusLabel->setText("Invalid move: choose an empty cell and an unused number");
    }
}

// Computer players play one move at a time, with a short pause so you can watch
void NumericalWindow::runAiTurns() {
    if (!game || game->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (game->get_current_player().get_type() == bgf::PlayerType::HUMAN) return;

    int myId = gameId;
    QTimer::singleShot(500, this, [this, myId]() {
        if (myId != gameId) return; // a new game started, so stop this one
        if (game->step_ai()) {
            updateScreen();
            runAiTurns();
        }
    });
}

void NumericalWindow::updateScreen() {
    const auto matrix = game->get_board().get_display_matrix();
    bool isOver = (game->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            int v = matrix[r][c];
            cells[r][c]->setText(v == 0 ? " " : QString::number(v)); // 0 means empty
        }
    }

    refreshNumberChoices();

    if (isOver) {
        QString msg = QString::fromStdString(game->get_status_message());
        statusLabel->setText(msg);
        QMessageBox::information(this, "Game Over", msg);
    } else {
        statusLabel->setText("Turn: " + QString::fromStdString(game->get_current_player().get_name()));
    }
}