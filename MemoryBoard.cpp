#include "MemoryBoard.h"

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MemoryBoard::has_three_in_row(char symbol) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
            return true;

        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol)
            return true;
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col) || board[row][col] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    n_moves++;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_row(player.get_symbol());
}

bool MemoryBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9;
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] == ' ')
                moves.emplace_back(row, col, symbol);
        }
    }

    return moves;
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display(3, std::vector<char>(3, ' '));

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] != ' ')
                display[row][col] = '#';
        }
    }

    return display;
}
