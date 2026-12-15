#include "SUS_TTT.h"
#include <algorithm>
#include <iostream>
#include <limits>


// ==================== XOBoard ====================


SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}


bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();


    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }


    board[x][y] = sym;
    ++n_moves;

    int points = scoreCounter(x, y);
    if (sym == 'U') {
        score_U += points;
    }
    else {
        score_S += points;
    }

    cout << "Score S: " << score_S <<" | U: " << score_U <<endl;


    return true;
}

int SUSBoard::scoreCounter(int x, int y) {
    int count = 0;

            if (board[x][0] == 'S' && board[x][1] == 'U' && board[x][2] == 'S') count++;
            if (board[0][y] == 'S' && board[1][y] == 'U' && board[2][y] == 'S') count++;

            if (x==y && board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') count++;
            if (x+y==2 && board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') count++;

    return count;
    }



bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    int points = scoreCounter(x, y);
    if (board[x][y] == 'U') score_U -= points;
    else                    score_S -= points;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves<9) return false;
    char s = player.get_symbol();

    if (score_S > score_U && s == 'S') {
        return true;
    }
    else if (score_S < score_U && s == 'U') {
        return true;
    }

    return false;


}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = player.get_symbol();
    return (s == 'S' && score_S < score_U) || (s == 'U' && score_U < score_S);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && score_S == score_U;
}


std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}


std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


// ==================== SUSMinimaxPlayer ====================


SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


char SUSMinimaxPlayer::opponent_symbol() const {
    // AI: in SUS each player only ever places their own letter, so the opponent is the other one
    return (this->symbol == 'S') ? 'U' : 'S';
}


int SUSMinimaxPlayer::count_points(const std::array<std::array<char, 3>, 3>& grid, int x, int y) const {
    // AI: same rule as SUSBoard::scoreCounter (count the S-U-S lines through the cell just played),
    // AI: but done on the AI's own grid so the real board's scores and cout are never touched
    int count = 0;

    if (grid[x][0] == 'S' && grid[x][1] == 'U' && grid[x][2] == 'S') count++;
    if (grid[0][y] == 'S' && grid[1][y] == 'U' && grid[2][y] == 'S') count++;

    if (x == y && grid[0][0] == 'S' && grid[1][1] == 'U' && grid[2][2] == 'S') count++;
    if (x + y == 2 && grid[0][2] == 'S' && grid[1][1] == 'U' && grid[2][0] == 'S') count++;

    return count;
}


int SUSMinimaxPlayer::minimax(std::array<std::array<char, 3>, 3>& grid, int depth, bool is_maximizing,
                              int score_self, int score_opp) const {
    char mover = is_maximizing ? this->symbol : opponent_symbol();
    bool any_move = false;
    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (grid[i][j] != BLANK) continue;
            any_move = true;

            // AI: points go to whoever placed the letter that completed S-U-S
            grid[i][j] = mover;
            int points = count_points(grid, i, j);
            int score = is_maximizing
                ? minimax(grid, depth + 1, false, score_self + points, score_opp)
                : minimax(grid, depth + 1, true, score_self, score_opp + points);
            grid[i][j] = BLANK;

            best_score = is_maximizing ? std::max(best_score, score)
                                       : std::min(best_score, score);
        }
    }

    // AI: board is full (same as is_win / is_draw at 9 moves), the higher score wins
    if (!any_move) {
        if (score_self > score_opp) return 10 - depth;
        if (score_self < score_opp) return depth - 10;
        return 0;
    }

    return best_score;
}


std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;


    std::vector<bgf::Move<char>> candidates = board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;


    // AI: copy the board into a plain grid so the search never calls update_board / undo_move
    std::array<std::array<char, 3>, 3> grid;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            grid[i][j] = board->get_cell(i, j);


    // AI: the 3x3 board is small enough to search every move to the end, so no depth limit is needed
    bgf::Move<char> best_move = candidates[0];
    int best_score = std::numeric_limits<int>::min();
    for (const auto& move : candidates) {
        int x = move.get_x();
        int y = move.get_y();

        grid[x][y] = this->symbol;
        int points = count_points(grid, x, y);
        int score = minimax(grid, 1, false, points, 0);
        grid[x][y] = BLANK;

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


// ==================== XOConsoleUI ====================


SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };


    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}


std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";


    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }


    return bgf::Move<char>(x, y, player.get_symbol());
}