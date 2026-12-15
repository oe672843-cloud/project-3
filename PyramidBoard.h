#pragma once
#include "BoardGame_Framework.h"

class PyramidBoard : public bgf::Board<char> {
public:
    PyramidBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

private:
    bool is_valid_cell(int row, int col) const;
    bool has_three_in_line(char symbol) const;
};
