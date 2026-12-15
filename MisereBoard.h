#pragma once

#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class MisereBoard : public Board<char> {
private:
    bool check_three(char s) const;

public:
    MisereBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};
