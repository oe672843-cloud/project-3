#pragma once
#include "BoardGame_Framework.h"

class TicTacToeUI : public bgf::ConsoleUI<char> {
public:
    TicTacToeUI();
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
