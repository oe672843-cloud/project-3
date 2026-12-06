#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <utility>

class InfinityBoard : public bgf::Board<char> {
private:
    std::vector<std::pair<int, int>> xMoves;
    std::vector<std::pair<int, int>> oMoves;

    bool has_three_in_row(char symbol) const {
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

public:
    InfinityBoard() : bgf::Board<char>(3, 3, ' ') {}

    bool update_board(const bgf::Move<char>& move) override {
        int row = move.get_x();
        int col = move.get_y();
        char symbol = move.get_symbol();

        if (!in_bounds(row, col) || board[row][col] != ' ')
            return false;

        if (symbol != 'X' && symbol != 'O')
            return false;

        board[row][col] = symbol;

        std::vector<std::pair<int, int>>& playerMoves =
            (symbol == 'X') ? xMoves : oMoves;

        playerMoves.push_back({row, col});

        if (playerMoves.size() > 3) {
            int oldRow = playerMoves.front().first;
            int oldCol = playerMoves.front().second;

            board[oldRow][oldCol] = ' ';
            playerMoves.erase(playerMoves.begin());
        }

        n_moves++;
        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override {
        return has_three_in_row(player.get_symbol());
    }

    bool is_draw(const bgf::Player<char>&) const override {
        return false;
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;

        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                if (board[row][col] == ' ')
                    moves.emplace_back(row, col, symbol);
            }
        }

        return moves;
    }

    std::vector<std::vector<char>> get_display_matrix() const override {
        std::vector<std::vector<char>> display = board;

        if (xMoves.size() == 3) {
            int row = xMoves.front().first;
            int col = xMoves.front().second;
            display[row][col] = 'x';
        }

        if (oMoves.size() == 3) {
            int row = oMoves.front().first;
            int col = oMoves.front().second;
            display[row][col] = 'o';
        }

        return display;
    }
};
