#include "MisereBoard.h"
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
