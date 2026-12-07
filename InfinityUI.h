#pragma once

#include "BoardGame_Framework.h"

class InfinityUI : public bgf::ConsoleUI<char> {
public:
    InfinityUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};
