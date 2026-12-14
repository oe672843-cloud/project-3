#include "Misere_Game.h"
#include <iostream>

using namespace std;
using namespace bgf;

MisereBoard::MisereBoard() : Board<char>(3, 3, '.') {
}

bool MisereBoard::check_three(char s) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    return false;
}

bool MisereBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != '.') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereBoard::is_win(const Player<char>& player) const {
    return false;
}

bool MisereBoard::is_lose(const Player<char>& player) const {
    return check_three(player.get_symbol());
}

bool MisereBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '.') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

MisereConsoleUI::MisereConsoleUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> MisereConsoleUI::setup_players() {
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

optional<Move<char>> MisereConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input, enter row and col (0-2): ";
    }
    return Move<char>(x, y, player.get_symbol());
}