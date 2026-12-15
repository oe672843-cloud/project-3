#pragma once

class GameMenu {
public:
    void showMenu();

private:
    int readChoice(int maxChoice);
    void showGroupMenu();
    void showIndividualMenu();
    void runInfinityGame();
    void runNumericalTicTacToe();
    void runFiveByFiveGame();
    void runWordTicTacToe();
    void runTicTacToe4x4();
    void runMemoryTicTacToe();
    void runPyramidTicTacToe();
    void runSUSGame();
    void runFourInARowGame();
    void runMisereGame();
    void runDiamondGame();
};
