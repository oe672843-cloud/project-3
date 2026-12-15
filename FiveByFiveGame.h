#pragma once

#include "BoardGame_Framework.h"
#include <vector>

using namespace std;
using namespace bgf;

class FiveByFiveBoard : public Board<char> {
private:
    int count_sequences(char symbol) const;
    int get_player_score(char symbol) const;

public:
    FiveByFiveBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class FiveByFiveUI : public ConsoleUI<char> {
public:
    FiveByFiveUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
