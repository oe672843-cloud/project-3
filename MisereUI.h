#pragma once

#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class MisereUI : public ConsoleUI<char> {
public:
    MisereUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
