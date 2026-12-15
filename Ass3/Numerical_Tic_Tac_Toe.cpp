//
// Created by X VISION on 12/4/2026.
//

#include "Numerical_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>


// ==================== XOBoard ====================


Numerical_Tic_Tac_ToeBoard::Numerical_Tic_Tac_ToeBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}


bool Numerical_Tic_Tac_ToeBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();


    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (sym<1 || sym>9) {return false;}
    if (numbers[sym]==true){return false;}
    if ((n_moves%2==0 && sym%2==0) || (n_moves%2==1 && sym%2==1)) {return false;}

    board[x][y] = sym;
    numbers[sym]=true;
    ++n_moves;
    return true;
}


bool Numerical_Tic_Tac_ToeBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }


    board[x][y] = BLANK;
    numbers[sym] = false;
    --n_moves;
    return true;
}


bool Numerical_Tic_Tac_ToeBoard::is_win(const bgf::Player<int>& player) const {
    //int s = player.get_symbol();
    int sym = player.get_symbol();


    for (int i = 0; i < 3; ++i) {
        if ( ((board[i][0]!=BLANK && board[i][1]!=BLANK && board[i][2]!=BLANK) &&
            (board[i][0] + board[i][1] + board[i][2] == 15)) ||
            ((board[0][i]!=BLANK && board[1][i]!=BLANK && board[2][i]!=BLANK) &&
            (board[0][i] + board[1][i] + board[2][i] == 15))) {
                return true;
        }
    }
    if (((board[0][0]!=BLANK && board[1][1]!=BLANK && board[2][2]!=BLANK) &&
            (board[0][0] + board[1][1] + board[2][2] == 15)) ||
            ((board[0][2]!=BLANK && board[1][1]!=BLANK && board[2][0]!=BLANK) &&
            (board[0][2] + board[1][1] + board[2][0] == 15))){
            return true;
            }
    return false;
}


bool Numerical_Tic_Tac_ToeBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::unique_ptr<bgf::Board<int>> Numerical_Tic_Tac_ToeBoard::clone() const {
    return std::make_unique<Numerical_Tic_Tac_ToeBoard>(*this);
}


std::vector<bgf::Move<int>> Numerical_Tic_Tac_ToeBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    moves.reserve(45);


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (int k = 1; k < 10; ++k) {
                    if (numbers[k]) continue;        // already used
                    if (k % 2 != symbol) continue;   // wrong group (1 = odd, 0 = even)
                    moves.emplace_back(i, j, k);
                }
            }

        }
    }
    return moves;
}


// ==================== XOMinimaxPlayer ====================


NumericalPlayer::NumericalPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {
}


int NumericalPlayer::opponent_symbol() const {
    return 1-symbol;
}


int NumericalPlayer::minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<int> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<int> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);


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

std::optional<bgf::Move<int>> NumericalPlayer::choose_move() {
    const bgf::Board<int>* board = this->get_board_ptr();
    if (!board) return std::nullopt;


    std::unique_ptr<bgf::Board<int>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;


    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;


    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;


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


    NumericalConsoleUI::NumericalConsoleUI(): bgf::ConsoleUI<int>(3) {
    }


    std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
        auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);


            switch (type) {
                case bgf::PlayerType::RANDOM:
                    return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
                case bgf::PlayerType::AI:
                    return std::make_shared<NumericalPlayer>(name, symbol);
                case bgf::PlayerType::HUMAN:
                default:
                    return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
            }
        };


        return {
            create_player("Player odd",1 ),
            create_player("Player even", 0)
        };
    }


    std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
        int x, y,number;
        std::cout << "\n" << player.get_name() << " (" << (player.get_symbol()==1? "odd":"even")
            << "), enter x and y (0 to 2) and Number: ";


        while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 || number<1 || number>9) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers between 0 and 2 and value (1->9): ";
        }


        return bgf::Move<int>(x, y, number);
}

