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


int FiveByFiveMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);


    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;


    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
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


    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;


    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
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