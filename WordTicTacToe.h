#pragma once

#include "BoardGame_Framework.h"
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;
using namespace bgf;

class WordTicTacToeBoard : public Board<char> {
private:
    unordered_set<string> dictionary;
    char last_player_symbol;
    bool last_move_made_word;
    bool load_dictionary(const string& file_name);
    bool is_valid_word(const string& word) const;
    bool check_word_through(int row, int column) const;

public:
    WordTicTacToeBoard(const string& dictionary_file = "dic.txt");
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    bool dictionary_loaded() const;
    int dictionary_size() const;
};

class WordTicTacToeUI : public ConsoleUI<char> {
public:
    WordTicTacToeUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
