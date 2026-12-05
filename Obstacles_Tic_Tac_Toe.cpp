#include "Obstacles_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>


ObstaclesBoard::ObstaclesBoard() : bgf::Board<char>(6, 6, BLANK) {

}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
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

bool ObstaclesBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }


    board[x][y] = BLANK;
    --n_moves;
    return true;
}


bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();


   for (int i = 0; i < rows; ++i) {
       for (int j = 0; j < columns; ++j) {
           for (int k = 0; k < 4; ++k) {
           }
       }
   }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s && board[3][3]) ||
        (board[2][2] && board[3][3] == s && board[4][4] == s && board[5][5] == s)||
        (board[0][5] == s && board[1][4] == s && board[2][3] == s && board[3][2] == s) ||
            (board[3][2] == s && board[4][1] == s && board[4][5] == s);
}


bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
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