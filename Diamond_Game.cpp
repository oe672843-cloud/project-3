#include "Diamond_Game.h"
#include <iostream>
#include <cmath>

using namespace std;
using namespace bgf;

DiamondBoard::DiamondBoard() : Board<char>(5, 5, ' ') {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (is_valid_cell(i, j)) {
                board[i][j] = '.';
            }
        }
    }
}

bool DiamondBoard::is_valid_cell(int x, int y) {
    if (x < 0 || x >= 5 || y < 0 || y >= 5) {
        return false;
    }
    return abs(x - 2) + abs(y - 2) <= 2;
}

int DiamondBoard::count_dir(char s, int dr, int dc) const {
    int max_len = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == s) {
                int len = 0;
                int x = i;
                int y = j;
                while (is_valid_cell(x, y) && board[x][y] == s) {
                    len++;
                    x += dr;
                    y += dc;
                }
                if (len > max_len) {
                    max_len = len;
                }
            }
        }
    }
    return max_len;
}

bool DiamondBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] != '.') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    int d[4];
    d[0] = count_dir(s, 0, 1);
    d[1] = count_dir(s, 1, 0);
    d[2] = count_dir(s, 1, 1);
    d[3] = count_dir(s, 1, -1);

    for (int i = 0; i < 4; i++) {
        if (d[i] >= 4) {
            for (int j = 0; j < 4; j++) {
                if (i != j && d[j] >= 3) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == '.') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

DiamondConsoleUI::DiamondConsoleUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> DiamondConsoleUI::setup_players() {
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

optional<Move<char>> DiamondConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-4): ";
    while (!(cin >> x >> y) || !DiamondBoard::is_valid_cell(x, y)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid cell, enter valid diamond row and col (0-4): ";
    }
    return Move<char>(x, y, player.get_symbol());
}