#pragma once

#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class DiamondUI : public ConsoleUI<char> {
public:
    DiamondUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
