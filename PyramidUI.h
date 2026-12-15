#pragma once
#include "BoardGame_Framework.h"

class PyramidUI : public bgf::ConsoleUI<char> {
public:
    PyramidUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};
