#include "FiveByFive_TTT.h"
#include <algorithm>
#include <iostream>
#include <limits>


// ==================== XOBoard ====================


FiveByFive_TTT::FiveByFive_TTT()
    : bgf::Board<char>(5, 5, BLANK) {
}


bool FiveByFive_TTT::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();


    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }


    board[x][y] = sym;
    ++n_moves;
    return true;
}


bool FiveByFive_TTT::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }


    board[x][y] = BLANK;
    --n_moves;
    return true;
}


bool FiveByFive_TTT::is_win(const bgf::Player<char>& player) const {
    if (n_moves<24){return false;}
    char me= player.get_symbol();
    char other= (me==('X'))? 'O':'X';
    return count_sequences(me)>count_sequences((other));
}

bool FiveByFive_TTT::is_lose(const bgf::Player<char>& player) const {
    if (n_moves<24){return false;}
    char me= player.get_symbol();
    char other= (me==('X'))? 'O':'X';
    return count_sequences(me)<count_sequences((other));
}


bool FiveByFive_TTT::is_draw(const bgf::Player<char>& player) const {
    if (n_moves<24){return false;}
    char me= player.get_symbol();
    char other= (me==('X'))? 'O':'X';
    return count_sequences(me)==count_sequences((other));
}


std::unique_ptr<bgf::Board<char>> FiveByFive_TTT::clone() const {
    return std::make_unique<FiveByFive_TTT>(*this);
}


std::vector<bgf::Move<char>> FiveByFive_TTT::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(24 - n_moves);


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
int FiveByFive_TTT:: count_sequences(char sym) const{
    int dirs[4][2]{{0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int count=0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (const auto& d : dirs) {
                int midX = i + d[0];
                int midY = j + d[1];
                int endX = i + 2 * d[0];
                int endY = j + 2 * d[1];

                if (!in_bounds(endX, endY)) continue;

                if (board[i][j] == sym &&
                    board[midX][midY] == sym &&
                    board[endX][endY] == sym) {
                    ++count;
                    }
            }
        }
    }

    return count;
}

// ==================== XOMinimaxPlayer ====================


FiveByFiveMinimaxPlayer::FiveByFiveMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


char FiveByFiveMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}


// AI: looks at every line of 3 cells. A line that only one player has marks in is still useful
// to that player, and it is worth more the closer it is to being complete
int FiveByFiveMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    const int dirs[4][2]{ {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    const int weight[4]{ 0, 1, 5, 100 }; // AI: value of 0, 1, 2 or 3 marks in one line
    int score = 0;


    for (int i = 0; i < sim_board.get_rows(); ++i) {
        for (int j = 0; j < sim_board.get_columns(); ++j) {
            for (const auto& d : dirs) {
                if (!sim_board.in_bounds(i + 2 * d[0], j + 2 * d[1])) continue;


                int mine = 0;
                int theirs = 0;
                for (int k = 0; k < 3; ++k) {
                    char cell = sim_board.get_cell(i + k * d[0], j + k * d[1]);
                    if (cell == this->symbol) ++mine;
                    else if (cell == opponent_symbol()) ++theirs;
                }


                if (theirs == 0) score += weight[mine];
                if (mine == 0) score -= weight[theirs]; // AI: subtracting makes the AI block you
            }
        }
    }
    return score;
}


int FiveByFiveMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    // AI: the game ends after 24 moves; a real result matters more than any estimate
    if (sim_board.is_win(*this)) return 100000;
    if (sim_board.is_lose(*this)) return -100000;
    if (sim_board.is_draw(*this)) return 0;
    if (depth == 0) return evaluate(sim_board); // AI: stop here so the move stays fast


    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth - 1, alpha, beta, false));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best_score);
            if (alpha >= beta) break; // AI: the opponent would never allow this branch
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth - 1, alpha, beta, true));
            sim_board.undo_move(move);
            beta = std::min(beta, best_score);
            if (alpha >= beta) break; // AI: we already have a better option elsewhere
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FiveByFiveMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;


    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;


    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;


    // AI: look 4 moves ahead early on, and solve the game exactly when 10 or fewer moves are left
    int moves_left = 24 - sim_board->get_n_moves();
    int depth = (moves_left <= 10) ? moves_left : 4;


    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;


    for (const auto& move : candidates) {
        sim_board->update_board(move);
        // AI: depth - 1 because this move is already the first one
        int score = minimax(*sim_board, depth - 1, best_score, std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);


        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }


    return best_move;
}


// ==================== XOConsoleUI ====================


FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };


    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";


    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }


    return bgf::Move<char>(x, y, player.get_symbol());
}