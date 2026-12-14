#include "FourByFour_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>


// ==================== XOBoard ====================


FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {

    //setting the board 
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    int to_x = move.get_x();
    int to_y = move.get_y();
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    char sym = move.get_symbol();


    if (!in_bounds(to_x, to_y) || board[to_x][to_y] != BLANK || !in_bounds(from_x, from_y)) {
        return false;
    }


    // moving from a place that actually have a symbol to a plae that is blank
    if (board[from_x][from_y] != sym || board[to_x][to_y] != BLANK)
    {
        return false;
    }

    //check that it only moves horizontal or vertical 
    int row_diff = abs(to_x - from_x);
    int col_diff = abs(to_y - from_y);

    if (row_diff + col_diff != 1)
    {
        return false;
    }

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;
    ++n_moves;
    return true;
}


bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();


    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }


    board[x][y] = BLANK;
    --n_moves;
    return true;
}

//same win condition like the ocstacles game but here we will just change the numbers to suit the 4 by 4 grid 
// we will not need any draw or lose functions, because this game ends only when someone wins 
bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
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

            for (int k = 1; k < 3; k++)
            {
                if (x < 2)
                {
                    if ((board[x + k][y] == s)) {
                        countX++;
                    }
                }

                if (y < 2) {
                    if ((board[x][y + k] == s)) {
                        countY++;
                    }
                }

                if (x < 2 && y < 2) {
                    if ((board[x + k][y + k] == s)) {
                        countZ++;
                    }
                }

                if (x >= 2 && y < 2) {
                    if ((board[x - k][y + k] == s)) {
                        countM++;
                    }
                }
            }


            if (countX == 3 || countY == 3 || countZ == 3 || countM == 3) {
                return true;

            }

        }
    }
    return false;
}


bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}


std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}


std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves; //empty list

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
                if (in_bounds(i - 1, j) && board[i - 1][j] == BLANK)
                {
                    moves.emplace_back(i - 1, j, symbol, i, j);
                }
                if (in_bounds(i, j -1 ) && board[i][j-1] == BLANK)
                {
                    moves.emplace_back(i, j -1, symbol, i, j);
                }
                if (in_bounds(i +1, j) && board[i+1][j] == BLANK)
                {
                    moves.emplace_back(i+1, j, symbol, i, j);
                }
                if (in_bounds(i , j+1) && board[i][j+1] == BLANK)
                {
                    moves.emplace_back(i , j+1, symbol, i, j);
                }

            }
        }
    }
    return moves; //return list
}
int FourByFourBoard::count_sequences(char sym) const {
    int dirs[4][2]{ {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int count = 0;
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



// ==================== XOConsoleUI ====================


FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);


        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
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


std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    int from_x, from_y;


    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from_x, from_y, to_x and to_y (0 to 3): ";


    while (!(std::cin >> from_x >> from_y >> x >> y) || x < 0 || x > 3 || y < 0 || y > 3 || from_x < 0|| from_x > 3 || from_y < 0 || from_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter 4 numbers between 0 and 3: ";
    }


    return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
}