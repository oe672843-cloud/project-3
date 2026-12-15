#include "SUSUI.h"
#include <iostream>
#include <string>

SUSUI::SUSUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (S)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (S)");

    std::string name2 = prompt_player_name("Player 2 (U)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (U)");

    std::shared_ptr<bgf::Player<char>> p1 =
        (type1 == bgf::PlayerType::RANDOM)
        ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(name1, 'S'))
        : std::make_shared<bgf::Player<char>>(name1, 'S', bgf::PlayerType::HUMAN);

    std::shared_ptr<bgf::Player<char>> p2 =
        (type2 == bgf::PlayerType::RANDOM)
        ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(name2, 'U'))
        : std::make_shared<bgf::Player<char>>(name2, 'U', bgf::PlayerType::HUMAN);

    return { p1, p2 };
}

std::optional<bgf::Move<char>> SUSUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1;
    int c = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter row and col (0-2): ";

    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    std::cin.ignore(10000, '\n');

    const bgf::Board<char>* b = player.get_board_ptr();
    if (!b || !b->in_bounds(r, c) || b->get_cell(r, c) != ' ') {
        return std::nullopt;
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}

void SUSUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n";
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
            std::cout << "---+---+---\n";
        }
    }
    std::cout << "\n";
}