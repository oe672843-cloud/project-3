#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <iostream>

using namespace std;

class NumericalTicTacToeBoard : public bgf::Board<int> {
private:
    array<bool, 10> used_numbers{};
    int expected_player_symbol;
    int last_player_symbol;

    bool has_line_sum_15() const;
    bool is_valid_number(int number, int player_symbol) const;

public:
    NumericalTicTacToeBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    vector<bgf::Move<int>> get_valid_moves(int player_symbol) const override;
};
