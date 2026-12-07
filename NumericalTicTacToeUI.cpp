#include "NumericalTicTacToeUI.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

NumericalTicTacToeUI::NumericalTicTacToeUI() : ConsoleUI<int>(3) {}

string NumericalTicTacToeUI::ask_player_name(int player_number) {
    string name;
    cout << "Enter Player " << player_number << " name: ";
    getline(cin >> ws, name);
    return name;
}

PlayerType NumericalTicTacToeUI::ask_player_type(int player_number) {
    int choice;

    cout << "Choose Player " << player_number << " type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";
    cout << "> ";

    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    return (choice == 1) ? PlayerType::HUMAN : PlayerType::RANDOM;
}

void NumericalTicTacToeUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\n      0   1   2\n";
    cout << "    -------------\n";

    for (int row = 0; row < 3; row++) {
        cout << " " << row << "  |";

        for (int col = 0; col < 3; col++) {
            if (matrix[row][col] == 0) {
                cout << " .  |";
            } else {
                cout << " " << matrix[row][col] << "  |";
            }
        }

        cout << "\n    -------------\n";
    }

    cout << "\n";
}

array<shared_ptr<Player<int>>, 2> NumericalTicTacToeUI::setup_players() {
    array<shared_ptr<Player<int>>, 2> players;

    for (int i = 0; i < 2; i++) {
        int player_symbol = i + 1;
        string name = ask_player_name(i + 1);
        PlayerType type = ask_player_type(i + 1);

        if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<int>>(name, player_symbol);
        } else {
            players[i] = make_shared<Player<int>>(name, player_symbol, PlayerType::HUMAN);
        }
    }

    cout << "\nPlayer 1 uses odd numbers: 1, 3, 5, 7, 9\n";
    cout << "Player 2 uses even numbers: 2, 4, 6, 8\n\n";

    return players;
}

optional<Move<int>> NumericalTicTacToeUI::get_human_move(const Player<int>& player) {
    int row, col, number;

    cout << player.get_name() << "'s turn. ";
    cout << "Enter row, column, and number: ";

    if (!(cin >> row >> col >> number)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<int>(row, col, number);
}
