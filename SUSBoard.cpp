#include "SUSBoard.h"
#include <iostream>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK), s_score(0), u_score(0) {}

int SUSBoard::count_sus() const {
    int total = 0;

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') {
            total++;
        }
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') {
            total++;
        }
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        total++;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
        total++;
    }

    return total;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;
    }
    if (sym != 'S' && sym != 'U') {
        return false;
    }

    int before = count_sus();
    board[r][c] = sym;
    int gained = count_sus() - before;

    if (sym == 'S') {
        s_score += gained;
    }
    else {
        u_score += gained;
    }

    n_moves++;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < rows* columns) {
        return false;
    }
    if (player.get_symbol() == 'S') {
        return s_score > u_score;
    }
    if (player.get_symbol() == 'U') {
        return u_score > s_score;
    }
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves >= rows * columns && s_score == u_score;
}

bool SUSBoard::is_game_over(const bgf::Player<char>& player) const {
    return n_moves >= rows * columns || is_win(player) || is_draw(player);
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    auto copy = std::make_unique<SUSBoard>();
    copy->board = board;
    copy->n_moves = n_moves;
    copy->s_score = s_score;
    copy->u_score = u_score;
    return copy;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char sym = (symbol == 'S' || symbol == 'U') ? symbol : 'S';

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == BLANK) {
                moves.push_back(bgf::Move<char>(r, c, sym));
            }
        }
    }
    return moves;
}