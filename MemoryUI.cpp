#include "MemoryUI.h"

MemoryUI::MemoryUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryUI::setup_players() {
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

void MemoryUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty())
        return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int col = 0; col < cols; col++)
        std::cout << std::setw(4) << col;
    std::cout << "\n   " << std::string(15, '-') << "\n";

    for (int row = 0; row < rows; row++) {
        std::cout << std::setw(2) << row << " |";
        for (int col = 0; col < cols; col++)
            std::cout << std::setw(3) << matrix[row][col] << " |";
        std::cout << "\n   " << std::string(15, '-') << "\n";
    }

    std::cout << "\nRemember the positions of your marks. Played cells are marked with #.\n\n";
}

std::optional<bgf::Move<char>> MemoryUI::get_human_move(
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
