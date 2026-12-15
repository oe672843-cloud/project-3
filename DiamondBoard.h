#pragma once

#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class DiamondBoard : public Board<char> {
private:
    int count_dir(char s, int dr, int dc) const;

public:
    DiamondBoard();
    static bool is_valid_cell(int x, int y);
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};
