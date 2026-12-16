#include "FourInARow_TTT.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

Connect4Board::Connect4Board() : bgf::Board<char>(6, 7, BLANK) {

}

bool Connect4Board::update_board(const bgf::Move<char>& move) {
    int x = -1 ;
    int y = move.get_y();
    char sym = move.get_symbol();

    if (y < 0 || y >= columns) return false;

    for (int i = rows-1; i >= 0 ; i--) {
        if (board[i][y] == BLANK) {
            x = i;
            break;
        }

    }

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }



    board[x][y] = sym;
    ++n_moves;
    return true;

}

bool Connect4Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }


    board[x][y] = BLANK;
    --n_moves;
    return true;
}


bool Connect4Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();


    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < columns; y++) {

            if ((board[x][y] != s)) {
                continue;
            }

            int countX = 1;
            int countY = 1;
            int countZ = 1;
            int countM = 1;

            for (int k = 1; k < 4; k++)
            {
                if (x < 3)
                {
                    if ((board[x + k][y] == s)) {
                        countX++;
                    }
                }

                if (y < 4) {
                    if ((board[x][y + k] == s)) {
                        countY++;
                    }
                }

                if (x < 3 && y < 4) {
                    if ((board[x + k][y + k] == s)) {
                        countZ++;
                    }
                }

                if (x >= 3 && y < 4) {
                    if ((board[x - k][y + k] == s)) {
                        countM++;
                    }
                }
            }


           if (countX == 4 || countY == 4 || countZ == 4 || countM == 4) {
               return true;

           }

        }
    }
  return false;
}


bool Connect4Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Connect4Board::clone() const {
    return std::make_unique<Connect4Board>(*this);
}

std::vector<bgf::Move<char>> Connect4Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);



        for (int j = 0; j < columns; ++j) {
            if (board[0][j] == BLANK) {
                moves.emplace_back(0, j, symbol);
            }
        }
    return moves;
}


// ==================== Connect4MinimaxPlayer ====================


Connect4MinimaxPlayer::Connect4MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


char Connect4MinimaxPlayer::opponent_symbol() const {
    // AI: the opponent is simply the other letter
    return (this->symbol == 'X') ? 'O' : 'X';
}


int Connect4MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    // AI: Connect4Board::is_win checks the symbol of the player it is given, so we need one probe per side
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);


    // AI: a faster win scores higher and a faster loss scores lower
    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    // AI: Connect 4 has too many positions to search to the end, so stop after 5 moves to stay fast
    if (sim_board.is_draw(self_probe) || depth >= 5) return 0;


    char mover = is_maximizing ? this->symbol : opponent_symbol();
    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(mover)) {
        // AI: undo_move can't be used here (valid moves have x = 0 but the piece lands lower in the column),
        // AI: so every branch plays on its own clone of the board instead
        std::unique_ptr<bgf::Board<char>> child = sim_board.clone();
        if (!child) continue;
        child->update_board(move);

        int score = minimax(*child, depth + 1, !is_maximizing);
        best_score = is_maximizing ? std::max(best_score, score)
                                   : std::min(best_score, score);
    }
    return best_score;
}

std::optional<bgf::Move<char>> Connect4MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;


    std::vector<bgf::Move<char>> candidates = board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;


    // AI: start from the first column, then keep the move with the best minimax score
    bgf::Move<char> best_move = candidates[0];
    int best_score = std::numeric_limits<int>::min();
    for (const auto& move : candidates) {
        std::unique_ptr<bgf::Board<char>> child = board->clone();
        if (!child) return std::nullopt;
        child->update_board(move);

        int score = minimax(*child, 1, false);

        // AI: when two columns score the same, prefer the one closer to the middle (column 3),
        // AI: because center pieces take part in the most possible lines
        int dist = (move.get_y() > 3) ? move.get_y() - 3 : 3 - move.get_y();
        int best_dist = (best_move.get_y() > 3) ? best_move.get_y() - 3 : 3 - best_move.get_y();

        if (score > best_score || (score == best_score && dist < best_dist)) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


// ==================== XOConsoleUI ====================

Connect4UI::Connect4UI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> Connect4UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<Connect4MinimaxPlayer>(name, symbol);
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


std::optional<bgf::Move<char>> Connect4UI::get_human_move(const bgf::Player<char>& player) {
    int x =0 , y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter y (0 to 6): ";


    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter number between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}