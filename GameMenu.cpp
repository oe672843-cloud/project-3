#include "GameMenu.h"
#include "InfinityBoard.h"
#include "InfinityUI.h"
#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include <iostream>
#include <limits>
#include <memory>

void GameMenu::showMenu() {
    int choice = 0;
    while (true) {
        std::cout << "\n========== GAME MENU ==========\n";
        std::cout << "1. Infinity Tic-Tac-Toe\n";
        std::cout << "2. Numerical Tic-Tac-Toe\n";
        std::cout << "3. Exit\n";
        std::cout << "Choose a game: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter 1, 2, or 3.\n";
            continue;
        }

        if (choice == 1) runInfinityGame();
        else if (choice == 2) runNumericalTicTacToe();
        else if (choice == 3) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice. Please choose 1, 2, or 3.\n";
        }
    }
}

void GameMenu::runInfinityGame() {
    auto board = std::make_shared<InfinityBoard>();
    auto ui = std::make_shared<InfinityUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::runNumericalTicTacToe() {
    auto board = std::make_shared<NumericalTicTacToeBoard>();
    auto ui = std::make_shared<NumericalTicTacToeUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
