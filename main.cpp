#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include <iostream>
#include <memory>

using namespace std;
using namespace bgf;

int main() {
    auto board = make_shared<NumericalTicTacToeBoard>();
    auto ui = make_shared<NumericalTicTacToeUI>();

    auto players = ui->setup_players();

    GameEngine<int> game(board, players, ui);
    game.run();

    return 0;
}
