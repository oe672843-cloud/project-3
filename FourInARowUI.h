#pragma once


#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class FourInARowUI : public bgf::ConsoleUI<char> {
public:
    FourInARowUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};

