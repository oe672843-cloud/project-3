#include "PyramidBoard.h"

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, ' ') {}

bool PyramidBoard::is_valid_cell(int row, int col) const {
    if (!in_bounds(row, col)) return false;
    if (row == 0) return col == 2;
    if (row == 1) return col >= 1 && col <= 3;
    return true;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_cell(row, col)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[row][col] != ' ') return false;

    board[row][col] = symbol;
    ++n_moves;
    return true;
}

bool PyramidBoard::has_three_in_line(char symbol) const {
    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (!is_valid_cell(row, col) || board[row][col] != symbol) continue;

            for (const auto& direction : directions) {
                int row2 = row + direction[0];
                int col2 = col + direction[1];
                int row3 = row + 2 * direction[0];
                int col3 = col + 2 * direction[1];

                if (is_valid_cell(row2, col2) && is_valid_cell(row3, col3) &&
                    board[row2][col2] == symbol && board[row3][col3] == symbol)
                    return true;
            }
        }
    }

    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>&) const {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (is_valid_cell(row, col) && board[row][col] == ' ')
                return false;
        }
    }
    return true;
}
