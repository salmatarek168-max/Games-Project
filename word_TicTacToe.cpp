#include "word_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cctype>
#include <fstream>
#include <unordered_set>
#include <string>


// ==================== XOBoard ====================


word_board::word_board()
    : bgf::Board<char>(3, 3, BLANK) {
}

const std::unordered_set<std::string>& word_board::getDict()  {
    static std::unordered_set<std::string> words=[] {
        std:: unordered_set<std::string> w;
        std::ifstream file("dic.txt");
        std::string line;
        while (file>>line) {
            w.insert(line);
        }
        return w;
    }();
    return words;
}


bool word_board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();


    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(sym))){
        return false;
    }


    board[x][y] = toupper(sym);
    ++n_moves;
    return true;
}


bool word_board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }


    board[x][y] = BLANK;
    --n_moves;
    return true;
}


bool word_board::is_win(const bgf::Player<char>& player) const {
    auto is_word = [&](char a, char b, char c) {
        if (a == BLANK || b == BLANK || c == BLANK) return false;
        std::string w;
        w += a;
        w += b;
        w += c;
        return getDict().count(w) > 0;
    };

    for (int i = 0; i < 3; ++i) {
        if (is_word(board[i][0], board[i][1], board[i][2])) return true; // row i
        if (is_word(board[0][i], board[1][i], board[2][i])) return true; // column i
    }

    return is_word(board[0][0], board[1][1], board[2][2])   // main diagonal
        || is_word(board[0][2], board[1][1], board[2][0]);  // anti-diagonal
}
bool word_board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}



std::unique_ptr<bgf::Board<char>> word_board::clone() const {
    return std::make_unique<word_board>(*this);
}


std::vector<bgf::Move<char>> word_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(234);


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char c='A'; c<='Z'; ++c) {
                    moves.emplace_back(i, j, c);
                }
            }
        }
    }
    return moves;
}


// ==================== XOMinimaxPlayer ====================


wordMinimaxPlayer::wordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


char wordMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}


int wordMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    // AI: a word on the board was made by whoever moved LAST
    if (sim_board.is_win(*this))
        return is_maximizing ? depth - 10 : 10 - depth;
    // AI: stop after the opponent's reply (depth 2) so it stays fast
    if (sim_board.is_draw(*this) || depth >= 2) return 0;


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

std::optional<bgf::Move<char>> wordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;


    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;


    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;


    for (const auto& move : candidates) {
        sim_board->update_board(move);
        bool wins=sim_board->is_win(*this);
        sim_board->undo_move(move);
        if (wins) return move;

    }


    // AI: no winning move, so pick the move with the best minimax score
    bgf::Move<char> best_move = candidates[0];
    int best_score = std::numeric_limits<int>::min();
    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


// ==================== XOConsoleUI ====================


wordConsoleUI::wordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> wordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<wordMinimaxPlayer>(name, symbol);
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


std::optional<bgf::Move<char>> wordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x y letter: ";


    while (!(std::cin >> x >> y>>letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
        !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 and a letter: ";
    }


    return bgf::Move<char>(x, y, toupper(letter));
}