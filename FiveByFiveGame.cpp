#include "FiveByFiveGame.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

FiveByFiveBoard::FiveByFiveBoard() : Board<char>(5, 5, '.') {}

bool FiveByFiveBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != '.')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    char expected = (n_moves % 2 == 0) ? 'X' : 'O';
    if (symbol != expected || n_moves >= 24)
        return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

int FiveByFiveBoard::count_sequences(char symbol) const {
    int count = 0;
    const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] != symbol)
                continue;

            for (const auto& direction : directions) {
                int end_r = r + 2 * direction[0];
                int end_c = c + 2 * direction[1];

                if (end_r < 0 || end_r >= 5 || end_c < 0 || end_c >= 5)
                    continue;

                if (board[r + direction[0]][c + direction[1]] == symbol &&
                    board[end_r][end_c] == symbol) {
                    count++;
                }
            }
        }
    }

    return count;
}

int FiveByFiveBoard::get_player_score(char symbol) const {
    return count_sequences(symbol);
}

bool FiveByFiveBoard::is_win(const Player<char>& player) const {
    if (n_moves != 24)
        return false;

    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_player_score(player.get_symbol()) > get_player_score(opponent);
}

bool FiveByFiveBoard::is_lose(const Player<char>& player) const {
    if (n_moves != 24)
        return false;

    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_player_score(player.get_symbol()) < get_player_score(opponent);
}

bool FiveByFiveBoard::is_draw(const Player<char>& player) const {
    if (n_moves != 24)
        return false;

    return get_player_score('X') == get_player_score('O');
}

vector<Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    if ((symbol != 'X' && symbol != 'O') || n_moves >= 24)
        return moves;

    char expected = (n_moves % 2 == 0) ? 'X' : 'O';
    if (symbol != expected)
        return moves;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == '.')
                moves.push_back(Move<char>(r, c, symbol));
        }
    }

    return moves;
}

FiveByFiveUI::FiveByFiveUI() : ConsoleUI<char>(2) {}

array<shared_ptr<Player<char>>, 2> FiveByFiveUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string name;
        int type;
        char symbol = (i == 0) ? 'X' : 'O';

        cout << "Enter Player " << i + 1 << " name: ";
        getline(cin >> ws, name);

        cout << "Choose " << name << " type:\n1. Human\n2. Random Computer\n> ";
        while (!(cin >> type) || type < 1 || type > 2) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Choose 1 for Human or 2 for Random Computer: ";
        }

        if (type == 1)
            players[i] = make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        else
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
    }

    return players;
}

optional<Move<char>> FiveByFiveUI::get_human_move(const Player<char>& player) {
    int row, column;
    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0-4): ";

    if (!(cin >> row >> column)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(row, column, player.get_symbol());
}
