#include "NumericalTicTacToeBoard.h"
#include <iostream>

using namespace std;
using namespace bgf;

NumericalTicTacToeBoard::NumericalTicTacToeBoard()
    : Board<int>(3, 3, 0), expected_player_symbol(1), last_player_symbol(0) {
    used_numbers.fill(false);
}

bool NumericalTicTacToeBoard::is_valid_number(int number, int player_symbol) const {
    if (number < 1 || number > 9 || used_numbers[number]) {
        return false;
    }

    if (player_symbol == 1) {
        return number % 2 == 1;
    }

    if (player_symbol == 2) {
        return number % 2 == 0;
    }

    return false;
}

bool NumericalTicTacToeBoard::update_board(const Move<int>& move) {
    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(row, col)) {
        return false;
    }

    if (board[row][col] != 0) {
        return false;
    }

    if (!is_valid_number(number, expected_player_symbol)) {
        return false;
    }

    board[row][col] = number;
    used_numbers[number] = true;
    n_moves++;

    last_player_symbol = expected_player_symbol;
    expected_player_symbol = (expected_player_symbol == 1) ? 2 : 1;

    return true;
}

bool NumericalTicTacToeBoard::has_line_sum_15() const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }

        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }

    return false;
}

bool NumericalTicTacToeBoard::is_win(const Player<int>& player) const {
    return player.get_symbol() == last_player_symbol && has_line_sum_15();
}

bool NumericalTicTacToeBoard::is_draw(const Player<int>&) const {
    return n_moves == 9 && !has_line_sum_15();
}

vector<Move<int>> NumericalTicTacToeBoard::get_valid_moves(int player_symbol) const {
    vector<Move<int>> moves;

    if (player_symbol != expected_player_symbol) {
        return moves;
    }

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] == 0) {
                for (int number = 1; number <= 9; number++) {
                    if (is_valid_number(number, player_symbol)) {
                        moves.emplace_back(row, col, number);
                    }
                }
            }
        }
    }

    return moves;
}
