#pragma once



#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int lowest_empty_row(int col) const;
    bool has_four(char sym) const;

public:
    FourInARowBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_game_over(const bgf::Player<char>& player) const ;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

