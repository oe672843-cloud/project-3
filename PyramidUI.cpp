#include "PyramidUI.h"
#include <iomanip>
#include <limits>

PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    const int cellWidth = 8;
    const int gap = 2;
    const int boardWidth = 5 * cellWidth + 4 * gap;

    auto print_cells = [&](int row, int firstCol, int count, int indent) {
        std::cout << std::string(indent + 1, ' ');
        for (int i = 0; i < count; ++i) {
            char value = matrix[row][firstCol + i] == ' ' ? '-' : matrix[row][firstCol + i];
            std::cout << "|  " << value << "   |";
            if (i + 1 < count) std::cout << std::string(gap, ' ');
        }
        std::cout << "\n";
    };

    auto print_lines = [&](int count, int indent) {
        std::cout << std::string(indent + 1, ' ');
        for (int i = 0; i < count; ++i) {
            std::cout << std::string(cellWidth, '-');
            if (i + 1 < count) std::cout << std::string(gap, ' ');
        }
        std::cout << "\n";
    };

    auto print_coordinates = [&](int row, int firstCol, int count, int indent) {
        std::cout << std::string(indent + 1, ' ');
        for (int i = 0; i < count; ++i) {
            std::string coordinate = "(" + std::to_string(row) + "," + std::to_string(firstCol + i) + ")";
            int leftPadding = (cellWidth - static_cast<int>(coordinate.size())) / 2;
            int rightPadding = cellWidth - static_cast<int>(coordinate.size()) - leftPadding;
            std::cout << std::string(leftPadding, ' ') << coordinate << std::string(rightPadding, ' ');
            if (i + 1 < count) std::cout << std::string(gap, ' ');
        }
        std::cout << "\n";
    };

    const int topIndent = (boardWidth - cellWidth) / 2;
    const int middleIndent = (boardWidth - (3 * cellWidth + 2 * gap)) / 2;

    std::cout << "\n";
    print_cells(0, 2, 1, topIndent);
    print_lines(1, topIndent);
    print_coordinates(0, 2, 1, topIndent);

    std::cout << "\n";
    print_cells(1, 1, 3, middleIndent);
    print_lines(3, middleIndent);
    print_coordinates(1, 1, 3, middleIndent);

    std::cout << "\n";
    print_cells(2, 0, 5, 0);
    print_lines(5, 0);
    print_coordinates(2, 0, 5, 0);
    std::cout << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    std::string firstName = prompt_player_name("Player 1 (X)");
    std::string secondName = prompt_player_name("Player 2 (O)");

    return {
        std::make_shared<bgf::Player<char>>(firstName, 'X', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(secondName, 'O', bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;

    std::cout << player.get_name() << " (" << player.get_symbol() << ")\n";
    std::cout << "Enter row and column (example: 2 3): ";

    if (!(std::cin >> row >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
