#ifndef UNICODE
#define UNICODE
#endif

#ifndef _UNICODE
#define _UNICODE
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <array>
#include <memory>
#include <string>
#include <vector>
#include "BoardGame_Framework.h"
#include "SUSBoard.h"
#include "FourInARowBoard.h"
#include "InfinityBoard.h"
#include "NumericalTicTacToeBoard.h"
#include "PyramidBoard.h"
#include "DiamondBoard.h"
#include "FiveByFiveGame.h"
#include "MemoryBoard.h"
#include "TicTacToe4x4.h"
#include "WordTicTacToe.h"
#include "MisereBoard.h"

namespace {

    enum class ScreenMode {
        MODE_SELECT,
        GROUPED_MENU,
        INDIVIDUAL_MENU,
        SUS_GAME,
        FOUR_GAME,
        INFINITY_GAME,
        NUMERICAL_GAME,
        PYRAMID_GAME,
        DIAMOND_GAME,
        FIVE_GAME,
        MEMORY_GAME,
        TTT4X4_GAME,
        WORD_GAME,
        MISERE_GAME
    };

    constexpr int ID_BTN_SELECT_GROUPED = 90;
    constexpr int ID_BTN_SELECT_INDIVIDUAL = 91;
    constexpr int ID_BTN_BACK_TO_MODES = 92;

    constexpr int ID_BTN_MENU_SUS = 101;
    constexpr int ID_BTN_MENU_FOUR = 102;
    constexpr int ID_BTN_MENU_INFINITY = 103;
    constexpr int ID_BTN_MENU_NUMERICAL = 104;
    constexpr int ID_BTN_MENU_PYRAMID = 108;
    constexpr int ID_BTN_MENU_DIAMOND = 109;
    constexpr int ID_BTN_MENU_FIVE = 110;
    constexpr int ID_BTN_MENU_MEMORY = 111;
    constexpr int ID_BTN_MENU_TTT4X4 = 112;
    constexpr int ID_BTN_MENU_WORD = 113;
    constexpr int ID_BTN_MENU_MISERE = 114;

    constexpr int ID_BTN_BACK = 105;
    constexpr int ID_BTN_TOGGLE_SYMBOL = 106;
    constexpr int ID_BTN_P2_TYPE = 107;
    constexpr int ID_GRID_BASE = 1000;

    constexpr COLORREF COL_RED = RGB(200, 40, 200);
    constexpr COLORREF COL_WHITE = RGB(255, 0, 255);
    constexpr COLORREF COL_BLACK = RGB(20, 20, 20);

    ScreenMode g_mode = ScreenMode::MODE_SELECT;
    ScreenMode g_last_menu = ScreenMode::GROUPED_MENU;
    char g_sus_symbol = 'S';
    char g_word_letter = 'A';
    bool g_p2_random = false;
    bool g_has_selected_origin = false;
    int g_origin_row = -1;
    int g_origin_col = -1;
    std::array<bool, 10> g_used_nums = {};

    HBRUSH g_red_brush = CreateSolidBrush(COL_RED);
    HBRUSH g_white_brush = CreateSolidBrush(COL_WHITE);
    HBRUSH g_black_brush = CreateSolidBrush(COL_BLACK);
    HPEN g_black_pen = CreatePen(PS_SOLID, 2, COL_BLACK);

    std::shared_ptr<SUSBoard> g_sus_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_sus_players;
    std::unique_ptr<bgf::GameEngine<char>> g_sus_engine;

    std::shared_ptr<FourInARowBoard> g_four_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_four_players;
    std::unique_ptr<bgf::GameEngine<char>> g_four_engine;

    std::shared_ptr<InfinityBoard> g_inf_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_inf_players;
    std::unique_ptr<bgf::GameEngine<char>> g_inf_engine;

    std::shared_ptr<NumericalTicTacToeBoard> g_num_board;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> g_num_players;
    std::unique_ptr<bgf::GameEngine<int>> g_num_engine;

    std::shared_ptr<PyramidBoard> g_pyr_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_pyr_players;
    std::unique_ptr<bgf::GameEngine<char>> g_pyr_engine;

    std::shared_ptr<DiamondBoard> g_dia_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_dia_players;
    std::unique_ptr<bgf::GameEngine<char>> g_dia_engine;

    std::shared_ptr<FiveByFiveBoard> g_five_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_five_players;
    std::unique_ptr<bgf::GameEngine<char>> g_five_engine;

    std::shared_ptr<MemoryBoard> g_mem_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_mem_players;
    std::unique_ptr<bgf::GameEngine<char>> g_mem_engine;

    std::shared_ptr<TicTacToe4x4> g_4x4_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_4x4_players;
    std::unique_ptr<bgf::GameEngine<char>> g_4x4_engine;

    std::shared_ptr<WordTicTacToeBoard> g_word_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_word_players;
    std::unique_ptr<bgf::GameEngine<char>> g_word_engine;

    std::shared_ptr<MisereBoard> g_misere_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> g_misere_players;
    std::unique_ptr<bgf::GameEngine<char>> g_misere_engine;

    HWND g_btn_select_grouped = nullptr;
    HWND g_btn_select_individual = nullptr;
    HWND g_btn_back_to_modes = nullptr;

    HWND g_btn_sus = nullptr;
    HWND g_btn_four = nullptr;
    HWND g_btn_infinity = nullptr;
    HWND g_btn_numerical = nullptr;
    HWND g_btn_pyramid = nullptr;
    HWND g_btn_diamond = nullptr;
    HWND g_btn_five = nullptr;
    HWND g_btn_memory = nullptr;
    HWND g_btn_ttt4x4 = nullptr;
    HWND g_btn_word = nullptr;
    HWND g_btn_misere = nullptr;

    HWND g_btn_back = nullptr;
    HWND g_btn_symbol = nullptr;
    HWND g_btn_p2_type = nullptr;
    HWND g_lbl_status = nullptr;
    std::vector<HWND> g_grid_buttons;

    std::wstring to_wide(const std::string& s) {
        if (s.empty()) return L"";
        int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
        if (len <= 0) {
            len = MultiByteToWideChar(CP_ACP, 0, s.c_str(), -1, nullptr, 0);
            std::wstring w(len > 0 ? len - 1 : 0, L'\0');
            if (len > 0) MultiByteToWideChar(CP_ACP, 0, s.c_str(), -1, &w[0], len);
            return w;
        }
        std::wstring w(len - 1, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], len);
        return w;
    }

    void destroy_grid_buttons() {
        for (HWND h : g_grid_buttons) {
            if (h) DestroyWindow(h);
        }
        g_grid_buttons.clear();
    }

    int pick_next_num_for_symbol(int sym) {
        if (sym == 1) {
            int odds[5] = { 1, 3, 5, 7, 9 };
            for (int n : odds) {
                if (!g_used_nums[n]) return n;
            }
        }
        else if (sym == 2) {
            int evens[4] = { 2, 4, 6, 8 };
            for (int n : evens) {
                if (!g_used_nums[n]) return n;
            }
        }
        return -1;
    }

    void sync_used_nums_from_board() {
        for (int i = 0; i < 10; i++) g_used_nums[i] = false;
        if (!g_num_board) return;
        for (int r = 0; r < g_num_board->get_rows(); r++) {
            for (int c = 0; c < g_num_board->get_columns(); c++) {
                int val = g_num_board->get_cell(r, c);
                if (val >= 1 && val <= 9) {
                    g_used_nums[val] = true;
                }
            }
        }
    }

    void start_sus_match() {
        g_sus_symbol = 'S';
        g_sus_board = std::make_shared<SUSBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'S', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'U'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'U', bgf::PlayerType::HUMAN);

        g_sus_players = { p1, p2 };
        g_sus_engine = std::make_unique<bgf::GameEngine<char>>(g_sus_board, g_sus_players, nullptr);

        if (g_sus_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_sus_engine->step_ai();
        }
    }

    void start_four_match() {
        g_four_board = std::make_shared<FourInARowBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_four_players = { p1, p2 };
        g_four_engine = std::make_unique<bgf::GameEngine<char>>(g_four_board, g_four_players, nullptr);

        if (g_four_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_four_engine->step_ai();
        }
    }

    void start_infinity_match() {
        g_inf_board = std::make_shared<InfinityBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_inf_players = { p1, p2 };
        g_inf_engine = std::make_unique<bgf::GameEngine<char>>(g_inf_board, g_inf_players, nullptr);

        if (g_inf_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_inf_engine->step_ai();
        }
    }

    void start_numerical_match() {
        for (int i = 0; i < 10; i++) g_used_nums[i] = false;
        g_num_board = std::make_shared<NumericalTicTacToeBoard>();

        auto p1 = std::make_shared<bgf::Player<int>>("Player 1 (Odd)", 1, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<int>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<int>>(std::make_shared<bgf::RandomPlayer<int>>("Bot (Even)", 2))
            : std::make_shared<bgf::Player<int>>("Player 2 (Even)", 2, bgf::PlayerType::HUMAN);

        g_num_players = { p1, p2 };
        g_num_engine = std::make_unique<bgf::GameEngine<int>>(g_num_board, g_num_players, nullptr);

        if (g_num_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_num_engine->step_ai();
            sync_used_nums_from_board();
        }
    }

    void start_pyramid_match() {
        g_pyr_board = std::make_shared<PyramidBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_pyr_players = { p1, p2 };
        g_pyr_engine = std::make_unique<bgf::GameEngine<char>>(g_pyr_board, g_pyr_players, nullptr);

        if (g_pyr_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_pyr_engine->step_ai();
        }
    }

    void start_diamond_match() {
        g_dia_board = std::make_shared<DiamondBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_dia_players = { p1, p2 };
        g_dia_engine = std::make_unique<bgf::GameEngine<char>>(g_dia_board, g_dia_players, nullptr);

        if (g_dia_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_dia_engine->step_ai();
        }
    }

    void start_five_match() {
        g_five_board = std::make_shared<FiveByFiveBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_five_players = { p1, p2 };
        g_five_engine = std::make_unique<bgf::GameEngine<char>>(g_five_board, g_five_players, nullptr);

        if (g_five_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_five_engine->step_ai();
        }
    }

    void start_memory_match() {
        g_mem_board = std::make_shared<MemoryBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_mem_players = { p1, p2 };
        g_mem_engine = std::make_unique<bgf::GameEngine<char>>(g_mem_board, g_mem_players, nullptr);

        if (g_mem_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_mem_engine->step_ai();
        }
    }

    void start_ttt4x4_match() {
        g_has_selected_origin = false;
        g_origin_row = -1;
        g_origin_col = -1;
        g_4x4_board = std::make_shared<TicTacToe4x4>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'O', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'X'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'X', bgf::PlayerType::HUMAN);

        g_4x4_players = { p1, p2 };
        g_4x4_engine = std::make_unique<bgf::GameEngine<char>>(g_4x4_board, g_4x4_players, nullptr);

        if (g_4x4_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_4x4_engine->step_ai();
        }
    }

    void start_word_match() {
        g_word_letter = 'A';
        g_word_board = std::make_shared<WordTicTacToeBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_word_players = { p1, p2 };
        g_word_engine = std::make_unique<bgf::GameEngine<char>>(g_word_board, g_word_players, nullptr);

        if (g_word_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_word_engine->step_ai();
        }
    }

    void start_misere_match() {
        g_misere_board = std::make_shared<MisereBoard>();

        auto p1 = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2 = g_p2_random
            ? std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>("Bot", 'O'))
            : std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);

        g_misere_players = { p1, p2 };
        g_misere_engine = std::make_unique<bgf::GameEngine<char>>(g_misere_board, g_misere_players, nullptr);

        if (g_misere_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            g_misere_engine->step_ai();
        }
    }

    void rebuild_grid(HWND hwnd, int rows, int cols) {
        destroy_grid_buttons();
        const int start_x = 40;
        const int start_y = 110;
        const int cell_w = 64;
        const int cell_h = 54;
        const int gap = 4;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                int id = ID_GRID_BASE + r * cols + c;
                HWND btn = CreateWindowW(
                    L"BUTTON",
                    L"",
                    WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                    start_x + c * (cell_w + gap),
                    start_y + r * (cell_h + gap),
                    cell_w,
                    cell_h,
                    hwnd,
                    reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                    GetModuleHandleW(nullptr),
                    nullptr);
                g_grid_buttons.push_back(btn);
            }
        }
    }

    void set_mode_select_visible(int cmd_show) {
        ShowWindow(g_btn_select_grouped, cmd_show);
        ShowWindow(g_btn_select_individual, cmd_show);
    }

    void set_all_game_buttons_visible(int cmd_show) {
        ShowWindow(g_btn_sus, cmd_show);
        ShowWindow(g_btn_four, cmd_show);
        ShowWindow(g_btn_infinity, cmd_show);
        ShowWindow(g_btn_numerical, cmd_show);
        ShowWindow(g_btn_pyramid, cmd_show);
        ShowWindow(g_btn_diamond, cmd_show);
        ShowWindow(g_btn_five, cmd_show);
        ShowWindow(g_btn_memory, cmd_show);
        ShowWindow(g_btn_ttt4x4, cmd_show);
        ShowWindow(g_btn_word, cmd_show);
        ShowWindow(g_btn_misere, cmd_show);
    }

    void layout_menu_buttons(ScreenMode menu_mode) {
        set_all_game_buttons_visible(SW_HIDE);
        const int x = 40;
        const int w = 260;
        const int h = 30;
        const int step = 34;
        int idx = 0;

        auto place = [&](HWND btn) {
            MoveWindow(btn, x, 80 + idx * step, w, h, TRUE);
            ShowWindow(btn, SW_SHOW);
            idx++;
            };

        if (menu_mode == ScreenMode::GROUPED_MENU) {
            place(g_btn_infinity);
            place(g_btn_numerical);
            place(g_btn_memory);
        }
        else if (menu_mode == ScreenMode::INDIVIDUAL_MENU) {
            place(g_btn_sus);
            place(g_btn_four);
            place(g_btn_pyramid);
            place(g_btn_diamond);
            place(g_btn_five);
            place(g_btn_ttt4x4);
            place(g_btn_word);
            place(g_btn_misere);
        }
    }

    bool is_menu_mode(ScreenMode m) {
        return m == ScreenMode::GROUPED_MENU || m == ScreenMode::INDIVIDUAL_MENU;
    }

    void refresh_ui() {
        if (g_btn_p2_type) {
            SetWindowTextW(g_btn_p2_type, g_p2_random ? L"P2: Random Bot" : L"P2: Human");
        }

        if (g_mode == ScreenMode::MODE_SELECT) {
            set_mode_select_visible(SW_SHOW);
            set_all_game_buttons_visible(SW_HIDE);
            ShowWindow(g_btn_back_to_modes, SW_HIDE);
            ShowWindow(g_btn_back, SW_HIDE);
            ShowWindow(g_btn_symbol, SW_HIDE);
            ShowWindow(g_btn_p2_type, SW_HIDE);
            destroy_grid_buttons();
            if (g_lbl_status) {
                SetWindowTextW(g_lbl_status, L"Select how you want to play:");
            }
            return;
        }

        set_mode_select_visible(SW_HIDE);
        ShowWindow(g_btn_p2_type, SW_SHOW);

        if (g_mode == ScreenMode::GROUPED_MENU || g_mode == ScreenMode::INDIVIDUAL_MENU) {
            layout_menu_buttons(g_mode);
            ShowWindow(g_btn_back_to_modes, SW_SHOW);
            ShowWindow(g_btn_back, SW_HIDE);
            ShowWindow(g_btn_symbol, SW_HIDE);
            destroy_grid_buttons();
            if (g_lbl_status) {
                SetWindowTextW(
                    g_lbl_status,
                    g_mode == ScreenMode::GROUPED_MENU
                    ? L"Grouped Game (game) - Choose a game:"
                    : L"Individual Game - Choose a game:");
            }
            return;
        }

        set_all_game_buttons_visible(SW_HIDE);
        ShowWindow(g_btn_back_to_modes, SW_HIDE);
        ShowWindow(g_btn_back, SW_SHOW);
        ShowWindow(g_btn_symbol, (g_mode == ScreenMode::SUS_GAME || g_mode == ScreenMode::WORD_GAME) ? SW_SHOW : SW_HIDE);

        if (g_mode == ScreenMode::SUS_GAME && g_sus_board && g_sus_engine) {
            SetWindowTextW(g_btn_symbol, g_sus_symbol == 'S' ? L"Letter: S" : L"Letter: U");

            auto mat = g_sus_board->get_display_matrix();
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    SetWindowTextW(g_grid_buttons[r * 3 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_sus_engine->get_status_message());
            if (g_sus_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_sus_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::FOUR_GAME && g_four_board && g_four_engine) {
            auto mat = g_four_board->get_display_matrix();
            for (int r = 0; r < 6; r++) {
                for (int c = 0; c < 7; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    SetWindowTextW(g_grid_buttons[r * 7 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_four_engine->get_status_message());
            if (g_four_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_four_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::INFINITY_GAME && g_inf_board && g_inf_engine) {
            auto mat = g_inf_board->get_display_matrix();
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    SetWindowTextW(g_grid_buttons[r * 3 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_inf_engine->get_status_message());
            if (g_inf_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_inf_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::NUMERICAL_GAME && g_num_board && g_num_engine) {
            auto mat = g_num_board->get_display_matrix();
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    int val = mat[r][c];
                    std::wstring txt = (val == 0) ? L"" : std::to_wstring(val);
                    SetWindowTextW(g_grid_buttons[r * 3 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_num_engine->get_status_message());
            if (g_num_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                int sym = g_num_engine->get_current_player().get_symbol();
                int next_n = pick_next_num_for_symbol(sym);
                status += L" | Turn: " + to_wide(g_num_engine->get_current_player().get_name());
                if (next_n > 0) {
                    status += L" (Next: " + std::to_wstring(next_n) + L")";
                }
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::PYRAMID_GAME && g_pyr_board && g_pyr_engine) {
            auto mat = g_pyr_board->get_display_matrix();
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 5; c++) {
                    HWND btn = g_grid_buttons[r * 5 + c];
                    bool valid = (r == 0 && c == 2) || (r == 1 && c >= 1 && c <= 3) || (r == 2);
                    ShowWindow(btn, valid ? SW_SHOW : SW_HIDE);
                    if (valid) {
                        char ch = mat[r][c];
                        std::wstring txt = (ch == ' ') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                        SetWindowTextW(btn, txt.c_str());
                    }
                }
            }

            std::wstring status = to_wide(g_pyr_engine->get_status_message());
            if (g_pyr_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_pyr_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::DIAMOND_GAME && g_dia_board && g_dia_engine) {
            auto mat = g_dia_board->get_display_matrix();
            for (int r = 0; r < 5; r++) {
                for (int c = 0; c < 5; c++) {
                    HWND btn = g_grid_buttons[r * 5 + c];
                    bool valid = DiamondBoard::is_valid_cell(r, c);
                    ShowWindow(btn, valid ? SW_SHOW : SW_HIDE);
                    if (valid) {
                        char ch = mat[r][c];
                        std::wstring txt = (ch == ' ') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                        SetWindowTextW(btn, txt.c_str());
                    }
                }
            }

            std::wstring status = to_wide(g_dia_engine->get_status_message());
            if (g_dia_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_dia_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::FIVE_GAME && g_five_board && g_five_engine) {
            auto mat = g_five_board->get_display_matrix();
            for (int r = 0; r < 5; r++) {
                for (int c = 0; c < 5; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ' || ch == '.') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    SetWindowTextW(g_grid_buttons[r * 5 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_five_engine->get_status_message());
            if (g_five_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_five_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::MEMORY_GAME && g_mem_board && g_mem_engine) {
            auto mat = g_mem_board->get_display_matrix();
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    SetWindowTextW(g_grid_buttons[r * 3 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_mem_engine->get_status_message());
            if (g_mem_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_mem_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::TTT4X4_GAME && g_4x4_board && g_4x4_engine) {
            auto mat = g_4x4_board->get_display_matrix();
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    if (g_has_selected_origin && r == g_origin_row && c == g_origin_col) {
                        txt = L"[" + txt + L"]";
                    }
                    SetWindowTextW(g_grid_buttons[r * 4 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_4x4_engine->get_status_message());
            if (g_4x4_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_4x4_engine->get_current_player().get_name());
                status += g_has_selected_origin ? L" (Select destination)" : L" (Select piece)";
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::WORD_GAME && g_word_board && g_word_engine) {
            std::wstring btn_txt = L"Letter: ";
            btn_txt += static_cast<wchar_t>(g_word_letter);
            SetWindowTextW(g_btn_symbol, btn_txt.c_str());

            auto mat = g_word_board->get_display_matrix();
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ' || ch == '.') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    SetWindowTextW(g_grid_buttons[r * 3 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_word_engine->get_status_message());
            if (g_word_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_word_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
        else if (g_mode == ScreenMode::MISERE_GAME && g_misere_board && g_misere_engine) {
            auto mat = g_misere_board->get_display_matrix();
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    char ch = mat[r][c];
                    std::wstring txt = (ch == ' ' || ch == '.') ? L"" : std::wstring(1, static_cast<wchar_t>(ch));
                    SetWindowTextW(g_grid_buttons[r * 3 + c], txt.c_str());
                }
            }

            std::wstring status = to_wide(g_misere_engine->get_status_message());
            if (g_misere_engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                status += L" | Turn: " + to_wide(g_misere_engine->get_current_player().get_name());
            }
            SetWindowTextW(g_lbl_status, status.c_str());
        }
    }

    void reset_active_engines() {
        g_has_selected_origin = false;
        g_origin_row = -1;
        g_origin_col = -1;
        g_sus_engine.reset();
        g_sus_board.reset();
        g_four_engine.reset();
        g_four_board.reset();
        g_inf_engine.reset();
        g_inf_board.reset();
        g_num_engine.reset();
        g_num_board.reset();
        g_pyr_engine.reset();
        g_pyr_board.reset();
        g_dia_engine.reset();
        g_dia_board.reset();
        g_five_engine.reset();
        g_five_board.reset();
        g_mem_engine.reset();
        g_mem_board.reset();
        g_4x4_engine.reset();
        g_4x4_board.reset();
        g_word_engine.reset();
        g_word_board.reset();
        g_misere_engine.reset();
        g_misere_board.reset();
    }

    void switch_to_mode_select(HWND hwnd) {
        reset_active_engines();
        g_mode = ScreenMode::MODE_SELECT;
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_grouped_menu(HWND hwnd) {
        reset_active_engines();
        g_mode = ScreenMode::GROUPED_MENU;
        g_last_menu = ScreenMode::GROUPED_MENU;
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_individual_menu(HWND hwnd) {
        reset_active_engines();
        g_mode = ScreenMode::INDIVIDUAL_MENU;
        g_last_menu = ScreenMode::INDIVIDUAL_MENU;
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_menu(HWND hwnd) {
        reset_active_engines();
        g_mode = g_last_menu;
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_sus(HWND hwnd) {
        g_mode = ScreenMode::SUS_GAME;
        start_sus_match();
        rebuild_grid(hwnd, 3, 3);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_four(HWND hwnd) {
        g_mode = ScreenMode::FOUR_GAME;
        start_four_match();
        rebuild_grid(hwnd, 6, 7);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_infinity(HWND hwnd) {
        g_mode = ScreenMode::INFINITY_GAME;
        start_infinity_match();
        rebuild_grid(hwnd, 3, 3);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_numerical(HWND hwnd) {
        g_mode = ScreenMode::NUMERICAL_GAME;
        start_numerical_match();
        rebuild_grid(hwnd, 3, 3);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_pyramid(HWND hwnd) {
        g_mode = ScreenMode::PYRAMID_GAME;
        start_pyramid_match();
        rebuild_grid(hwnd, 3, 5);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_diamond(HWND hwnd) {
        g_mode = ScreenMode::DIAMOND_GAME;
        start_diamond_match();
        rebuild_grid(hwnd, 5, 5);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_five(HWND hwnd) {
        g_mode = ScreenMode::FIVE_GAME;
        start_five_match();
        rebuild_grid(hwnd, 5, 5);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_memory(HWND hwnd) {
        g_mode = ScreenMode::MEMORY_GAME;
        start_memory_match();
        rebuild_grid(hwnd, 3, 3);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_ttt4x4(HWND hwnd) {
        g_mode = ScreenMode::TTT4X4_GAME;
        start_ttt4x4_match();
        rebuild_grid(hwnd, 4, 4);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_word(HWND hwnd) {
        g_mode = ScreenMode::WORD_GAME;
        start_word_match();
        rebuild_grid(hwnd, 3, 3);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void switch_to_misere(HWND hwnd) {
        g_mode = ScreenMode::MISERE_GAME;
        start_misere_match();
        rebuild_grid(hwnd, 3, 3);
        refresh_ui();
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void handle_grid_click(int idx) {
        if (g_mode == ScreenMode::SUS_GAME && g_sus_engine) {
            if (g_sus_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_sus_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            bgf::Move<char> mv(idx / 3, idx % 3, g_sus_symbol);
            if (g_sus_engine->submit_move(mv)) {
                while (g_sus_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_sus_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_sus_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::FOUR_GAME && g_four_engine && g_four_board) {
            if (g_four_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_four_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            int col = idx % 7;
            int target_row = -1;
            for (int r = g_four_board->get_rows() - 1; r >= 0; r--) {
                if (g_four_board->get_cell(r, col) == ' ') {
                    target_row = r;
                    break;
                }
            }
            if (target_row < 0) return;

            char sym = g_four_engine->get_current_player().get_symbol();
            bgf::Move<char> mv(target_row, col, sym);
            if (g_four_engine->submit_move(mv)) {
                while (g_four_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_four_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_four_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::INFINITY_GAME && g_inf_engine) {
            if (g_inf_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_inf_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            char sym = g_inf_engine->get_current_player().get_symbol();
            bgf::Move<char> mv(idx / 3, idx % 3, sym);
            if (g_inf_engine->submit_move(mv)) {
                while (g_inf_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_inf_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_inf_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::NUMERICAL_GAME && g_num_engine) {
            if (g_num_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_num_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            int sym = g_num_engine->get_current_player().get_symbol();
            int num = pick_next_num_for_symbol(sym);
            if (num < 0) return;

            bgf::Move<int> mv(idx / 3, idx % 3, num);
            if (g_num_engine->submit_move(mv)) {
                g_used_nums[num] = true;
                while (g_num_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_num_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_num_engine->step_ai()) break;
                }
                sync_used_nums_from_board();
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::PYRAMID_GAME && g_pyr_engine) {
            if (g_pyr_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_pyr_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            char sym = g_pyr_engine->get_current_player().get_symbol();
            bgf::Move<char> mv(idx / 5, idx % 5, sym);
            if (g_pyr_engine->submit_move(mv)) {
                while (g_pyr_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_pyr_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_pyr_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::DIAMOND_GAME && g_dia_engine) {
            if (g_dia_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_dia_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            char sym = g_dia_engine->get_current_player().get_symbol();
            bgf::Move<char> mv(idx / 5, idx % 5, sym);
            if (g_dia_engine->submit_move(mv)) {
                while (g_dia_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_dia_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_dia_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::FIVE_GAME && g_five_engine) {
            if (g_five_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_five_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            char sym = g_five_engine->get_current_player().get_symbol();
            bgf::Move<char> mv(idx / 5, idx % 5, sym);
            if (g_five_engine->submit_move(mv)) {
                while (g_five_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_five_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_five_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::MEMORY_GAME && g_mem_engine) {
            if (g_mem_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_mem_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            char sym = g_mem_engine->get_current_player().get_symbol();
            bgf::Move<char> mv(idx / 3, idx % 3, sym);
            if (g_mem_engine->submit_move(mv)) {
                while (g_mem_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_mem_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_mem_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::TTT4X4_GAME && g_4x4_engine && g_4x4_board) {
            if (g_4x4_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_4x4_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            int r = idx / 4;
            int c = idx % 4;
            char sym = g_4x4_engine->get_current_player().get_symbol();

            if (!g_has_selected_origin) {
                if (g_4x4_board->get_cell(r, c) == sym) {
                    g_has_selected_origin = true;
                    g_origin_row = r;
                    g_origin_col = c;
                }
            }
            else {
                if (r == g_origin_row && c == g_origin_col) {
                    g_has_selected_origin = false;
                }
                else {
                    bgf::Move<char> mv(r, c, sym, g_origin_row, g_origin_col);
                    if (g_4x4_engine->submit_move(mv)) {
                        g_has_selected_origin = false;
                        while (g_4x4_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                            g_4x4_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                            if (!g_4x4_engine->step_ai()) break;
                        }
                    }
                    else if (g_4x4_board->get_cell(r, c) == sym) {
                        g_origin_row = r;
                        g_origin_col = c;
                    }
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::WORD_GAME && g_word_engine) {
            if (g_word_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_word_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            bgf::Move<char> mv(idx / 3, idx % 3, g_word_letter);
            if (g_word_engine->submit_move(mv)) {
                while (g_word_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_word_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_word_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
        else if (g_mode == ScreenMode::MISERE_GAME && g_misere_engine) {
            if (g_misere_engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
            if (g_misere_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

            char sym = g_misere_engine->get_current_player().get_symbol();
            bgf::Move<char> mv(idx / 3, idx % 3, sym);
            if (g_misere_engine->submit_move(mv)) {
                while (g_misere_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    g_misere_engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
                    if (!g_misere_engine->step_ai()) break;
                }
            }
            refresh_ui();
        }
    }

    void draw_styled_button(const DRAWITEMSTRUCT* dis, bool is_menu) {
        if (!dis) return;
        HDC hdc = dis->hDC;
        RECT rc = dis->rcItem;
        bool pressed = (dis->itemState & ODS_SELECTED) != 0;

        COLORREF bg = is_menu ? (pressed ? COL_BLACK : COL_WHITE) : (pressed ? RGB(210, 210, 210) : COL_WHITE);
        COLORREF fg = is_menu ? (pressed ? COL_WHITE : COL_BLACK) : COL_BLACK;
        COLORREF border = is_menu ? COL_BLACK : RGB(120, 120, 120);

        HBRUSH bg_brush = CreateSolidBrush(bg);
        HPEN pen = CreatePen(PS_SOLID, 2, border);
        HGDIOBJ old_brush = SelectObject(hdc, bg_brush);
        HGDIOBJ old_pen = SelectObject(hdc, pen);

        Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);

        wchar_t text[128] = {};
        GetWindowTextW(dis->hwndItem, text, 128);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, fg);
        DrawTextW(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        SelectObject(hdc, old_pen);
        SelectObject(hdc, old_brush);
        DeleteObject(pen);
        DeleteObject(bg_brush);
    }

    LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
        case WM_CREATE: {
            g_lbl_status = CreateWindowW(
                L"STATIC", L"Select how you want to play:",
                WS_CHILD | WS_VISIBLE,
                40, 12, 520, 22,
                hwnd, nullptr, GetModuleHandleW(nullptr), nullptr);

            g_btn_select_grouped = CreateWindowW(
                L"BUTTON", L"Grouped Game",
                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                40, 90, 260, 44,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_SELECT_GROUPED)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_select_individual = CreateWindowW(
                L"BUTTON", L"Individual Game",
                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                40, 148, 260, 44,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_SELECT_INDIVIDUAL)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_p2_type = CreateWindowW(
                L"BUTTON", L"P2: Human",
                WS_CHILD | BS_OWNERDRAW,
                40, 40, 150, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_P2_TYPE)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_back_to_modes = CreateWindowW(
                L"BUTTON", L"Change Mode",
                WS_CHILD | BS_OWNERDRAW,
                202, 40, 140, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_BACK_TO_MODES)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_sus = CreateWindowW(
                L"BUTTON", L"SUS (3x3)",
                WS_CHILD | BS_OWNERDRAW,
                40, 80, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_SUS)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_four = CreateWindowW(
                L"BUTTON", L"Four-in-a-row (6x7)",
                WS_CHILD | BS_OWNERDRAW,
                40, 114, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_FOUR)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_infinity = CreateWindowW(
                L"BUTTON", L"Infinity Tic-Tac-Toe (3x3)",
                WS_CHILD | BS_OWNERDRAW,
                40, 148, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_INFINITY)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_numerical = CreateWindowW(
                L"BUTTON", L"Numerical Tic-Tac-Toe (3x3)",
                WS_CHILD | BS_OWNERDRAW,
                40, 182, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_NUMERICAL)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_pyramid = CreateWindowW(
                L"BUTTON", L"Pyramid Tic-Tac-Toe (3x5)",
                WS_CHILD | BS_OWNERDRAW,
                40, 216, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_PYRAMID)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_diamond = CreateWindowW(
                L"BUTTON", L"Diamond Tic-Tac-Toe (5x5)",
                WS_CHILD | BS_OWNERDRAW,
                40, 250, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_DIAMOND)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_five = CreateWindowW(
                L"BUTTON", L"5x5 Tic-Tac-Toe (5x5)",
                WS_CHILD | BS_OWNERDRAW,
                40, 284, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_FIVE)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_memory = CreateWindowW(
                L"BUTTON", L"Memory Tic-Tac-Toe (3x3)",
                WS_CHILD | BS_OWNERDRAW,
                40, 318, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_MEMORY)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_ttt4x4 = CreateWindowW(
                L"BUTTON", L"Tic-Tac-Toe 4x4",
                WS_CHILD | BS_OWNERDRAW,
                40, 352, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_TTT4X4)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_word = CreateWindowW(
                L"BUTTON", L"Word Tic-Tac-Toe (3x3)",
                WS_CHILD | BS_OWNERDRAW,
                40, 386, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_WORD)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_misere = CreateWindowW(
                L"BUTTON", L"Misere Tic-Tac-Toe (3x3)",
                WS_CHILD | BS_OWNERDRAW,
                40, 420, 260, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_MENU_MISERE)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_back = CreateWindowW(
                L"BUTTON", L"Back to Menu",
                WS_CHILD | BS_PUSHBUTTON,
                210, 40, 140, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_BACK)),
                GetModuleHandleW(nullptr), nullptr);

            g_btn_symbol = CreateWindowW(
                L"BUTTON", L"Letter: S",
                WS_CHILD | BS_PUSHBUTTON,
                370, 40, 120, 30,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_TOGGLE_SYMBOL)),
                GetModuleHandleW(nullptr), nullptr);

            refresh_ui();
            return 0;
        }

        case WM_ERASEBKGND: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc;
            GetClientRect(hwnd, &rc);
            if (g_mode == ScreenMode::MODE_SELECT) {
                FillRect(hdc, &rc, g_red_brush);
                RECT card = { 28, 76, 312, 206 };
                HGDIOBJ old_brush = SelectObject(hdc, g_white_brush);
                HGDIOBJ old_pen = SelectObject(hdc, g_black_pen);
                Rectangle(hdc, card.left, card.top, card.right, card.bottom);
                SelectObject(hdc, old_pen);
                SelectObject(hdc, old_brush);
                return 1;
            }
            if (g_mode == ScreenMode::GROUPED_MENU) {
                FillRect(hdc, &rc, g_red_brush);
                RECT card = { 28, 72, 312, 188 };
                HGDIOBJ old_brush = SelectObject(hdc, g_white_brush);
                HGDIOBJ old_pen = SelectObject(hdc, g_black_pen);
                Rectangle(hdc, card.left, card.top, card.right, card.bottom);
                SelectObject(hdc, old_pen);
                SelectObject(hdc, old_brush);
                return 1;
            }
            if (g_mode == ScreenMode::INDIVIDUAL_MENU) {
                FillRect(hdc, &rc, g_red_brush);
                RECT card = { 28, 72, 312, 358 };
                HGDIOBJ old_brush = SelectObject(hdc, g_white_brush);
                HGDIOBJ old_pen = SelectObject(hdc, g_black_pen);
                Rectangle(hdc, card.left, card.top, card.right, card.bottom);
                SelectObject(hdc, old_pen);
                SelectObject(hdc, old_brush);
                return 1;
            }
            FillRect(hdc, &rc, reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1));
            return 1;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = reinterpret_cast<HDC>(wParam);
            if (g_mode == ScreenMode::MODE_SELECT || is_menu_mode(g_mode)) {
                SetBkColor(hdcStatic, COL_RED);
                SetTextColor(hdcStatic, COL_WHITE);
                return reinterpret_cast<LRESULT>(g_red_brush);
            }
            break;
        }

        case WM_DRAWITEM: {
            const DRAWITEMSTRUCT* dis = reinterpret_cast<const DRAWITEMSTRUCT*>(lParam);
            if (dis) {
                bool is_menu_style = (g_mode == ScreenMode::MODE_SELECT) || is_menu_mode(g_mode) ||
                    (dis->CtlID == ID_BTN_P2_TYPE) || (dis->CtlID == ID_BTN_BACK_TO_MODES);
                draw_styled_button(dis, is_menu_style);
                return TRUE;
            }
            break;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == ID_BTN_SELECT_GROUPED) {
                switch_to_grouped_menu(hwnd);
            }
            else if (id == ID_BTN_SELECT_INDIVIDUAL) {
                switch_to_individual_menu(hwnd);
            }
            else if (id == ID_BTN_BACK_TO_MODES) {
                switch_to_mode_select(hwnd);
            }
            else if (id == ID_BTN_MENU_SUS) {
                switch_to_sus(hwnd);
            }
            else if (id == ID_BTN_MENU_FOUR) {
                switch_to_four(hwnd);
            }
            else if (id == ID_BTN_MENU_INFINITY) {
                switch_to_infinity(hwnd);
            }
            else if (id == ID_BTN_MENU_NUMERICAL) {
                switch_to_numerical(hwnd);
            }
            else if (id == ID_BTN_MENU_PYRAMID) {
                switch_to_pyramid(hwnd);
            }
            else if (id == ID_BTN_MENU_DIAMOND) {
                switch_to_diamond(hwnd);
            }
            else if (id == ID_BTN_MENU_FIVE) {
                switch_to_five(hwnd);
            }
            else if (id == ID_BTN_MENU_MEMORY) {
                switch_to_memory(hwnd);
            }
            else if (id == ID_BTN_MENU_TTT4X4) {
                switch_to_ttt4x4(hwnd);
            }
            else if (id == ID_BTN_MENU_WORD) {
                switch_to_word(hwnd);
            }
            else if (id == ID_BTN_MENU_MISERE) {
                switch_to_misere(hwnd);
            }
            else if (id == ID_BTN_BACK) {
                switch_to_menu(hwnd);
            }
            else if (id == ID_BTN_TOGGLE_SYMBOL) {
                if (g_mode == ScreenMode::SUS_GAME) {
                    g_sus_symbol = (g_sus_symbol == 'S') ? 'U' : 'S';
                }
                else if (g_mode == ScreenMode::WORD_GAME) {
                    g_word_letter = (g_word_letter == 'Z') ? 'A' : static_cast<char>(g_word_letter + 1);
                }
                refresh_ui();
            }
            else if (id == ID_BTN_P2_TYPE) {
                g_p2_random = !g_p2_random;
                if (g_mode == ScreenMode::SUS_GAME) start_sus_match();
                else if (g_mode == ScreenMode::FOUR_GAME) start_four_match();
                else if (g_mode == ScreenMode::INFINITY_GAME) start_infinity_match();
                else if (g_mode == ScreenMode::NUMERICAL_GAME) start_numerical_match();
                else if (g_mode == ScreenMode::PYRAMID_GAME) start_pyramid_match();
                else if (g_mode == ScreenMode::DIAMOND_GAME) start_diamond_match();
                else if (g_mode == ScreenMode::FIVE_GAME) start_five_match();
                else if (g_mode == ScreenMode::MEMORY_GAME) start_memory_match();
                else if (g_mode == ScreenMode::TTT4X4_GAME) start_ttt4x4_match();
                else if (g_mode == ScreenMode::WORD_GAME) start_word_match();
                else if (g_mode == ScreenMode::MISERE_GAME) start_misere_match();
                refresh_ui();
            }
            else if (id >= ID_GRID_BASE) {
                handle_grid_click(id - ID_GRID_BASE);
            }
            return 0;
        }

        case WM_DESTROY:
            destroy_grid_buttons();
            if (g_red_brush) {
                DeleteObject(g_red_brush);
                g_red_brush = nullptr;
            }
            if (g_white_brush) {
                DeleteObject(g_white_brush);
                g_white_brush = nullptr;
            }
            if (g_black_brush) {
                DeleteObject(g_black_brush);
                g_black_brush = nullptr;
            }
            if (g_black_pen) {
                DeleteObject(g_black_pen);
                g_black_pen = nullptr;
            }
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)pCmdLine;

    const wchar_t CLASS_NAME[] = L"CS213GamesGUIWindow";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"CS213 Board Games GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 620, 520,
        nullptr, nullptr, hInstance, nullptr);

    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}