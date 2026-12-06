#include "Obstacles_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>


ObstaclesBoard::ObstaclesBoard() : bgf::Board<char>(6, 6, BLANK) {


}

//to randomly spawn obstacles + makes sure it spawn obstacles in the blank cells
void ObstaclesBoard::spawnObstacles()
{
    int obstaclesCount = 0;
    int blankCellsCount = 0;

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (board[i][j] == BLANK)
            {
                blankCellsCount++;
            }
        }
    }

    while (obstaclesCount != 2 && blankCellsCount != 0)
    {
        int r, c;
        r = std::rand() % 6;
        c = std::rand() % 6;

        if (board[r][c] == BLANK)
        {
            board[r][c] = Obstacle;
            obstaclesCount++;
            blankCellsCount--;
        }
    }

}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    bool isWinBoolean = false; //to stop spawning obstacles if we won

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }


    board[x][y] = sym;
    ++n_moves;

    // win check
    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < columns; y++) {

            if ((board[x][y] != sym)) {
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
                    if ((board[x + k][y] == sym)) {
                        countX++;
                    }
                }

                if (y < 3) {
                    if ((board[x][y + k] == sym)) {
                        countY++;
                    }
                }

                if (x < 3 && y < 3) {
                    if ((board[x + k][y + k] == sym)) {
                        countZ++;
                    }
                }

                if (x >= 3 && y < 3) {
                    if ((board[x - k][y + k] == sym)) {
                        countM++;
                    }
                }
            }



            if (countX == 4 || countY == 4 || countZ == 4 || countM == 4) {
                isWinBoolean = true;
            }

        }
    }

    //obstace generation condition
    if (n_moves % 2 == 0 && !isWinBoolean)
    {
        spawnObstacles();
    }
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

                if (y < 3) {
                    if ((board[x][y + k] == s)) {
                        countY++;
                    }
                }

                if (x < 3 && y < 3) {
                    if ((board[x + k][y + k] == s)) {
                        countZ++;
                    }
                }

                if (x >= 3 && y < 3) {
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