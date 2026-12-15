#pragma once
 
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class Numerical_Tic_Tac_ToeBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    bool numbers[10]={false,false,false,false,false,false,false,false,false};

public:
    Numerical_Tic_Tac_ToeBoard();


    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;


    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};


class NumericalPlayer : public bgf::Player<int> {
private:
    int opponent_symbol() const;
    int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const;


public:
    NumericalPlayer(std::string name, int symbol);


    std::optional<bgf::Move<int>> choose_move() override;
};


class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();
    void AINumber() {

    }


    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};