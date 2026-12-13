#include "GameMenu.h"
#include "InfinityBoard.h"
#include "InfinityUI.h"
#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include "SUSBoard.h"
#include "SUSUI.h"
#include "FourInARowBoard.h"
#include "FourInARowUI.h"
#include <iostream>
#include <limits>
#include <memory>

void GameMenu::showMenu() {
    int choice = 0;
    while (true) {
        std::cout << "\n========== GAME MENU ==========\n";
        std::cout << "1. Infinity Tic-Tac-Toe\n";
        std::cout << "2. Numerical Tic-Tac-Toe\n";
        std::cout << "3. SUS\n";
        std::cout << "4. Four-in-a-row\n";
        std::cout << "5. Exit\n";
        std::cout << "Choose a game: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter 1, 2, 3, 4, or 5.\n";
            continue;
        }

        if (choice == 1) runInfinityGame();
        else if (choice == 2) runNumericalTicTacToe();
        else if (choice == 3) runSUSGame();
        else if (choice == 4) runFourInARowGame();
        else if (choice == 5) {
            std::cout << "Goodbye!\n";
            break;
        }
        else {
            std::cout << "Invalid choice. Please choose 1, 2, 3, 4, or 5.\n";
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

void GameMenu::runSUSGame() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::runFourInARowGame() {
    auto board = std::make_shared<FourInARowBoard>();
    auto ui = std::make_shared<FourInARowUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}