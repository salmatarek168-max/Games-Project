#pragma once
#include "BoardGame_Framework.h"

using namespace bgf;
class ObstaclesBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char Obstacle = '#';

public:

    ObstaclesBoard() : Board<char>(6, 6, BLANK) {

    }

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    //bool is_lose(const Player<char>& player) const { return false; }
    bool is_draw(const Player<char>& player) const override;

    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};


class ObstaclesConsoleUI : public ConsoleUI<char> {
public:
    ObstaclesConsoleUI() : ConsoleUI<char>(3) {

    }
    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};