#include "FourInARowBoard.h"

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {}

int FourInARowBoard::lowest_empty_row(int col) const {
    if (col < 0 || col >= columns) {
        return -1;
    }
    for (int r = rows - 1; r >= 0; r--) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}

bool FourInARowBoard::has_four(char sym) const {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] != sym) {
                continue;
            }
            if (c + 3 < columns &&
                board[r][c + 1] == sym && board[r][c + 2] == sym && board[r][c + 3] == sym) {
                return true;
            }
            if (r + 3 < rows &&
                board[r + 1][c] == sym && board[r + 2][c] == sym && board[r + 3][c] == sym) {
                return true;
            }
            if (r + 3 < rows && c + 3 < columns &&
                board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym) {
                return true;
            }
            if (r - 3 >= 0 && c + 3 < columns &&
                board[r - 1][c + 1] == sym && board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym) {
                return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (sym == BLANK) {
        return false;
    }

    int r = lowest_empty_row(col);
    if (r < 0) {
        return false;
    }

    board[r][col] = sym;
    n_moves++;
    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= rows * columns && !is_win(player);
}

bool FourInARowBoard::is_game_over(const bgf::Player<char>& player) const {
    return is_win(player) || is_draw(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    auto copy = std::make_unique<FourInARowBoard>();
    copy->board = board;
    copy->n_moves = n_moves;
    return copy;
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; c++) {
        int r = lowest_empty_row(c);
        if (r >= 0) {
            moves.push_back(bgf::Move<char>(r, c, symbol));
        }
    }
    return moves;
}