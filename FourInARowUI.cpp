#include "FourInARowUI.h"
#include <iostream>
#include <string>

FourInARowUI::FourInARowUI() : bgf::ConsoleUI<char>(6) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");

    std::string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");

    std::shared_ptr<bgf::Player<char>> p1 =
        (type1 == bgf::PlayerType::RANDOM)
        ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(name1, 'X'))
        : std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);

    std::shared_ptr<bgf::Player<char>> p2 =
        (type2 == bgf::PlayerType::RANDOM)
        ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(name2, 'O'))
        : std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);

    return { p1, p2 };
}

std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
    int col = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0-6): ";

    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    std::cin.ignore(10000, '\n');

    const bgf::Board<char>* b = player.get_board_ptr();
    if (!b || col < 0 || col >= b->get_columns()) {
        return std::nullopt;
    }

    for (int r = b->get_rows() - 1; r >= 0; r--) {
        if (b->get_cell(r, col) == ' ') {
            return bgf::Move<char>(r, col, player.get_symbol());
        }
    }
    return std::nullopt;
}

void FourInARowUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n 0   1   2   3   4   5   6\n";
    for (int r = 0; r < static_cast<int>(matrix.size()); r++) {
        for (int c = 0; c < static_cast<int>(matrix[r].size()); c++) {
            char ch = matrix[r][c];
            std::cout << " " << (ch == ' ' ? '.' : ch) << " ";
            if (c + 1 < static_cast<int>(matrix[r].size())) {
                std::cout << "|";
            }
        }
        std::cout << "\n";
        if (r + 1 < static_cast<int>(matrix.size())) {
            std::cout << "---+---+---+---+---+---+---\n";
        }
    }
    std::cout << "\n";
}