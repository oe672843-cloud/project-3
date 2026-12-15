#pragma once

#include "BoardGame_Framework.h"
#include <iostream>

using namespace std;

class NumericalTicTacToeUI : public bgf::ConsoleUI<int> {
private:
    string ask_player_name(int player_number);
    bgf::PlayerType ask_player_type(int player_number);

public:
    NumericalTicTacToeUI();

    void display_board_matrix(const vector<vector<int>>& matrix) const override;
    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
