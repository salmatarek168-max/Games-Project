//
// Created by X VISION on 12/4/2026.
//

#pragma once

#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class Numerical_Tic_Tac_Toe : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';


public:
    Numerical_Tic_Tac_Toe();


    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;


    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class NumericalPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;


public:
    NumericalPlayer(std::string name, char symbol);


    std::optional<bgf::Move<char>> choose_move() override;
};




