#include "TicTacToeUI.h"
#include <limits>

TicTacToeUI::TicTacToeUI() : bgf::ConsoleUI<char>(3) {}

void TicTacToeUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::vector<std::vector<char>> display = matrix;
    for (auto& row : display) {
        for (char& cell : row) {
            if (cell == ' ') cell = '-';
        }
    }
    bgf::ConsoleUI<char>::display_board_matrix(display);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> TicTacToeUI::setup_players() {
    std::string firstName = prompt_player_name("Player 1 (O)");
    std::string secondName = prompt_player_name("Player 2 (X)");

    return {
        std::make_shared<bgf::Player<char>>(firstName, 'O', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(secondName, 'X', bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<char>> TicTacToeUI::get_human_move(const bgf::Player<char>& player) {
    int fromRow, fromCol, toRow, toCol;

    std::cout << player.get_name() << " (" << player.get_symbol() << ")" << std::endl;
    std::cout << "Enter the row and column of the token to move (0-3): ";
    if (!(std::cin >> fromRow >> fromCol)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::cout << "Enter the destination row and column (0-3): ";
    if (!(std::cin >> toRow >> toCol)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    if (fromRow < 0 || fromRow > 3 || fromCol < 0 || fromCol > 3 ||
        toRow < 0 || toRow > 3 || toCol < 0 || toCol > 3) {
        return std::nullopt;
    }

    return bgf::Move<char>(toRow, toCol, player.get_symbol(), fromRow, fromCol);
}
