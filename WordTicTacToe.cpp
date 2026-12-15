#include "WordTicTacToe.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

WordTicTacToeBoard::WordTicTacToeBoard(const string& dictionary_file)
    : Board<char>(3, 3, '.'), last_player_symbol('\0'), last_move_made_word(false) {
    load_dictionary(dictionary_file);
}

bool WordTicTacToeBoard::load_dictionary(const string& file_name) {
    ifstream file(file_name);
    if (!file.is_open())
        return false;

    string word;
    while (file >> word) {
        if (word.size() != 3)
            continue;

        for (char& letter : word)
            letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));

        dictionary.insert(word);
    }

    return !dictionary.empty();
}

bool WordTicTacToeBoard::is_valid_word(const string& word) const {
    return dictionary.find(word) != dictionary.end();
}

bool WordTicTacToeBoard::check_word_through(int row, int column) const {
    const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    for (const auto& direction : directions) {
        for (int offset = 0; offset < 3; offset++) {
            int start_r = row - offset * direction[0];
            int start_c = column - offset * direction[1];
            int end_r = start_r + 2 * direction[0];
            int end_c = start_c + 2 * direction[1];

            if (!in_bounds(start_r, start_c) || !in_bounds(end_r, end_c))
                continue;

            string word;
            for (int i = 0; i < 3; i++)
                word += board[start_r + i * direction[0]][start_c + i * direction[1]];

            if (is_valid_word(word))
                return true;
        }
    }

    return false;
}

bool WordTicTacToeBoard::update_board(const Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(row, column) || board[row][column] != '.' || n_moves >= 9)
        return false;

    if (letter < 'A' || letter > 'Z')
        return false;

    board[row][column] = letter;
    n_moves++;
    last_player_symbol = (n_moves % 2 == 1) ? 'X' : 'O';
    last_move_made_word = check_word_through(row, column);
    return true;
}

bool WordTicTacToeBoard::is_win(const Player<char>& player) const {
    return last_move_made_word && player.get_symbol() == last_player_symbol;
}

bool WordTicTacToeBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !last_move_made_word;
}

vector<Move<char>> WordTicTacToeBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    if ((symbol != 'X' && symbol != 'O') || n_moves >= 9)
        return moves;

    char expected = (n_moves % 2 == 0) ? 'X' : 'O';
    if (symbol != expected)
        return moves;

    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            if (board[row][column] == '.') {
                for (char letter = 'A'; letter <= 'Z'; letter++)
                    moves.push_back(Move<char>(row, column, letter));
            }
        }
    }

    return moves;
}

bool WordTicTacToeBoard::dictionary_loaded() const {
    return !dictionary.empty();
}

int WordTicTacToeBoard::dictionary_size() const {
    return static_cast<int>(dictionary.size());
}

WordTicTacToeUI::WordTicTacToeUI() : ConsoleUI<char>(2) {}

array<shared_ptr<Player<char>>, 2> WordTicTacToeUI::setup_players() {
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

optional<Move<char>> WordTicTacToeUI::get_human_move(const Player<char>& player) {
    int row, column;
    char letter;

    cout << player.get_name() << " (" << player.get_symbol()
         << ") enter row, column and letter (example: 1 2 A): ";

    if (!(cin >> row >> column >> letter)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    return Move<char>(row, column, letter);
}
