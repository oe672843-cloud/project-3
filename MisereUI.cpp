#include "MisereUI.h"
#include <iostream>

using namespace std;
using namespace bgf;

MisereUI::MisereUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> MisereUI::setup_players() {
    string name1 = prompt_player_name("Player X");
    int t1;
    cout << "Choose Player X type:\n1. Human\n2. Random Computer\n> ";
    while (!(cin >> t1) || (t1 != 1 && t1 != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    shared_ptr<Player<char>> p1;
    if (t1 == 1)
        p1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);
    else
        p1 = make_shared<RandomPlayer<char>>(name1, 'X');

    string name2 = prompt_player_name("Player O");
    int t2;
    cout << "Choose Player O type:\n1. Human\n2. Random Computer\n> ";
    while (!(cin >> t2) || (t2 != 1 && t2 != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    shared_ptr<Player<char>> p2;
    if (t2 == 1)
        p2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);
    else
        p2 = make_shared<RandomPlayer<char>>(name2, 'O');

    return { p1, p2 };
}

optional<Move<char>> MisereUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input, enter row and col (0-2): ";
    }
    return Move<char>(x, y, player.get_symbol());
}
