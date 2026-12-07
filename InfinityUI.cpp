#include "InfinityUI.h"

InfinityUI::InfinityUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityUI::setup_players() {
    std::string name1, name2;

    std::cout << "Enter Player 1 name (X): ";
    std::getline(std::cin >> std::ws, name1);

    std::cout << "Enter Player 2 name (O): ";
    std::getline(std::cin >> std::ws, name2);

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = {
        std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN)
    };

    return players;
}

void InfinityUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty())
        return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(4) << j;
    std::cout << "\n   " << std::string(15, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            char cell = matrix[i][j];

            if (cell == 'x')
                std::cout << " \033[1;37;41m X \033[0m|";
            else if (cell == 'o')
                std::cout << " \033[1;30;43m O \033[0m|";
            else
                std::cout << std::setw(3) << cell << " |";
        }
        std::cout << "\n   " << std::string(15, '-') << "\n";
    }


}

std::optional<bgf::Move<char>> InfinityUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-2): ";

        if (!(std::cin >> row >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers.\n";
            continue;
        }

        const bgf::Board<char>* currentBoard = player.get_board_ptr();

        if (row < 0 || row > 2 || col < 0 || col > 2) {
            std::cout << "Invalid position. Row and column must be from 0 to 2. Try again.\n";
            continue;
        }

        if (currentBoard != nullptr && currentBoard->get_cell(row, col) != ' ') {
            std::cout << "This cell is already taken. Choose another cell.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
