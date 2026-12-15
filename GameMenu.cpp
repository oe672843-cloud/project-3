#include "GameMenu.h"
#include "InfinityBoard.h"
#include "InfinityUI.h"
#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include "FiveByFiveGame.h"
#include "WordTicTacToe.h"
#include "TicTacToe4x4.h"
#include "TicTacToeUI.h"
#include "MemoryBoard.h"
#include "MemoryUI.h"
#include "PyramidBoard.h"
#include "PyramidUI.h"
#include "SUSBoard.h"
#include "SUSUI.h"
#include "FourInARowBoard.h"
#include "FourInARowUI.h"
#include "MisereBoard.h"
#include "MisereUI.h"
#include "DiamondBoard.h"
#include "DiamondUI.h"
#include <iostream>
#include <limits>
#include <memory>
int GameMenu::readChoice(int maxChoice) {
    int choice = 0;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number from 1 to " << maxChoice << ".\n";
        return -1;
    }
    if (choice < 1 || choice > maxChoice) {
        std::cout << "Invalid choice. Please choose a number from 1 to " << maxChoice << ".\n";
        return -1;
    }
    return choice;
}

void GameMenu::showMenu() {
    while (true) {
        std::cout << "\n========== GAME MENU ==========\n";
        std::cout << "1. Group Games\n";
        std::cout << "2. Individual Games\n";
        std::cout << "3. Exit\n";
        std::cout << "Choose a category: ";

        int choice = readChoice(3);
        if (choice == -1) continue;

        if (choice == 1) showGroupMenu();
        else if (choice == 2) showIndividualMenu();
        else {
            std::cout << "Goodbye!\n";
            break;
        }
    }
}

void GameMenu::showGroupMenu() {
    while (true) {
        std::cout << "\n========== GROUP GAMES ==========\n";
        std::cout << "1. Infinity Tic-Tac-Toe\n";
        std::cout << "2. Numerical Tic-Tac-Toe\n";
        std::cout << "3. Memory Tic-Tac-Toe\n";
        std::cout << "4. Back\n";
        std::cout << "Choose a game: ";

        int choice = readChoice(4);
        if (choice == -1) continue;

        if (choice == 1) runInfinityGame();
        else if (choice == 2) runNumericalTicTacToe();
        else if (choice == 3) runMemoryTicTacToe();
        else break;
    }
}

void GameMenu::showIndividualMenu() {
    while (true) {
        std::cout << "\n========== INDIVIDUAL GAMES ==========\n";
        std::cout << "1. 5 x 5 Tic-Tac-Toe\n";
        std::cout << "2. Word Tic-Tac-Toe\n";
        std::cout << "3. 4 x 4 Moving Tic-Tac-Toe\n";
        std::cout << "4. Pyramid Tic-Tac-Toe\n";
        std::cout << "5. SUS\n";
        std::cout << "6. Four-in-a-row\n";
        std::cout << "7. Misere Tic-Tac-Toe\n";
        std::cout << "8. Diamond Tic-Tac-Toe\n";
        std::cout << "9. Back\n";
        std::cout << "Choose a game: ";

        int choice = readChoice(9);
        if (choice == -1) continue;

        if (choice == 1) runFiveByFiveGame();
        else if (choice == 2) runWordTicTacToe();
        else if (choice == 3) runTicTacToe4x4();
        else if (choice == 4) runPyramidTicTacToe();
        else if (choice == 5) runSUSGame();
        else if (choice == 6) runFourInARowGame();
        else if (choice == 7) runMisereGame();
        else if (choice == 8) runDiamondGame();
        else break;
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

void GameMenu::runFiveByFiveGame() {
    auto board = std::make_shared<FiveByFiveBoard>();
    auto ui = std::make_shared<FiveByFiveUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);

    std::cout << "\nThe game ends after 24 moves. The player with more three-in-a-row sequences wins.\n";
    game.run();
}

void GameMenu::runWordTicTacToe() {
    auto board = std::make_shared<WordTicTacToeBoard>("dic.txt");
    auto ui = std::make_shared<WordTicTacToeUI>();

    if (!board->dictionary_loaded()) {
        std::cout << "Could not load dic.txt or the dictionary is empty.\n";
        std::cout << "Put dic.txt beside the executable and run again.\n";
        return;
    }

    std::cout << "Loaded " << board->dictionary_size() << " three-letter words.\n";
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::runTicTacToe4x4() {
    auto board = std::make_shared<TicTacToe4x4>();
    auto ui = std::make_shared<TicTacToeUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::runMemoryTicTacToe() {
    auto board = std::make_shared<MemoryBoard>();
    auto ui = std::make_shared<MemoryUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::runPyramidTicTacToe() {
    auto board = std::make_shared<PyramidBoard>();
    auto ui = std::make_shared<PyramidUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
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

void GameMenu::runMisereGame() {
    auto board = std::make_shared<MisereBoard>();
    auto ui = std::make_shared<MisereUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::runDiamondGame() {
    auto board = std::make_shared<DiamondBoard>();
    auto ui = std::make_shared<DiamondUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
