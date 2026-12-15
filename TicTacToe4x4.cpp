#include "TicTacToe4x4.h"
#include <cstdlib>

TicTacToe4x4::TicTacToe4x4() : bgf::Board<char>(4, 4, ' ') {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool TicTacToe4x4::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int toRow = move.get_x();
    int toCol = move.get_y();
    int fromRow = *move.get_from_x();
    int fromCol = *move.get_from_y();
    char symbol = move.get_symbol();

    if (!in_bounds(fromRow, fromCol) || !in_bounds(toRow, toCol)) return false;
    if (board[fromRow][fromCol] != symbol || board[toRow][toCol] != ' ') return false;
    if (std::abs(fromRow - toRow) + std::abs(fromCol - toCol) != 1) return false;

    board[toRow][toCol] = symbol;
    board[fromRow][fromCol] = ' ';
    ++n_moves;
    return true;
}

bool TicTacToe4x4::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (board[row][col] != symbol) continue;

            for (const auto& direction : directions) {
                int endRow = row + 2 * direction[0];
                int endCol = col + 2 * direction[1];
                if (!in_bounds(endRow, endCol)) continue;

                bool threeInLine = true;
                for (int step = 1; step < 3; ++step) {
                    int nextRow = row + step * direction[0];
                    int nextCol = col + step * direction[1];
                    if (board[nextRow][nextCol] != symbol) {
                        threeInLine = false;
                        break;
                    }
                }
                if (threeInLine) return true;
            }
        }
    }
    return false;
}

bool TicTacToe4x4::is_draw(const bgf::Player<char>& player) const {
    return get_valid_moves(player.get_symbol()).empty();
}

std::vector<bgf::Move<char>> TicTacToe4x4::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (board[row][col] != symbol) continue;

            for (const auto& direction : directions) {
                int nextRow = row + direction[0];
                int nextCol = col + direction[1];
                if (in_bounds(nextRow, nextCol) && board[nextRow][nextCol] == ' ') {
                    moves.emplace_back(nextRow, nextCol, symbol, row, col);
                }
            }
        }
    }
    return moves;
}
