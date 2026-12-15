//
// Created by Tarek Abdo on 14/12/2026.
//

#include "Diamond_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

Diamond_Tic_Tac_ToeBoard::Diamond_Tic_Tac_ToeBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool Diamond_Tic_Tac_ToeBoard::update_board(const bgf::Move<char>& move) {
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

bool Diamond_Tic_Tac_ToeBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
int Diamond_Tic_Tac_ToeBoard::count_line(int r, int c, int dr, int dc, char s) const {
    int count = 0;
    for (int k = 0; k < 5; ++k) {
        int x=r+k*dr;
        int y=c+k*dc;
        if (!in_bounds(x, y) || board[x][y] != s) {
            break;
        }
        count ++;
    }
    return count;
}

bool Diamond_Tic_Tac_ToeBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    const int dirs[4][2]={{1,0},{0,1},{1,1},{1,-1}};
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            for (int d=0; d<4; ++d) {
                if (count_line(i, j, dirs[d][0], dirs[d][1], s)>=4) {
                    for (int a = 0; a < 5; ++a) {
                        for (int b = 0; b < 5; ++b) {
                            for (int e = 0; e < 4; ++e) {
                                if (e == d) continue;
                                if (count_line(a, b, dirs[e][0], dirs[e][1], s) >= 3) {
                                    int shared = 0;
                                    for (int p = 0; p < 4; ++p) {
                                        for (int q = 0; q < 3; ++q) {
                                            if (i + p * dirs[d][0] == a + q * dirs[e][0] &&
                                                j + p * dirs[d][1] == b + q * dirs[e][1]) {
                                                ++shared;
                                                }
                                        }
                                    }
                                    if (shared <= 1) return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool Diamond_Tic_Tac_ToeBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Diamond_Tic_Tac_ToeBoard::clone() const {
    return std::make_unique<Diamond_Tic_Tac_ToeBoard>(*this);
}

std::vector<bgf::Move<char>> Diamond_Tic_Tac_ToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XOMinimaxPlayer ====================

Diamond_Tic_Tac_ToeMinimaxPlayer::Diamond_Tic_Tac_ToeMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char Diamond_Tic_Tac_ToeMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
constexpr int depth_limit=4;

int Diamond_Tic_Tac_ToeMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth == depth_limit) {
        return 0;
    }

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

std::optional<bgf::Move<char>> Diamond_Tic_Tac_ToeMinimaxPlayer::choose_move() {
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

Diamond_Tic_Tac_ToeConsoleUI::Diamond_Tic_Tac_ToeConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Diamond_Tic_Tac_ToeConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Diamond_Tic_Tac_ToeMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> Diamond_Tic_Tac_ToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
void Diamond_Tic_Tac_ToeConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    int n = static_cast<int>(matrix.size());
    int size = 2 * n - 1;

    std::cout << "\n";
    for (int row = 0; row < size; ++row) {
        std::cout << "    ";
        for (int col = 0; col < size; ++col) {
            bool printed = false;
            for (int i = 0; i < n && !printed; ++i) {
                int j = row - i;
                if (j >= 0 && j < n && i - j + (n - 1) == col) {
                    std::cout << matrix[i][j] << "(" << i << "," << j << ") ";
                    printed = true;
                }
            }
            if (!printed) std::cout << "      ";
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}