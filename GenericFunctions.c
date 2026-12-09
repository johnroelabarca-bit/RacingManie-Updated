#include "GameHeaders.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

static void enable_ansi_windows(void) {
#ifdef _WIN32
    static int initialized = 0;
    if (!initialized) {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            if (GetConsoleMode(hOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, dwMode);
            }
        }
        initialized = 1;
    }
#endif
}

void clear_screen(void) {
    enable_ansi_windows();
    printf("\033[2J\033[H");
    fflush(stdout);
}

void getflush(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pause_enter(void) {
    printf("\n" CLR_CYAN "Press Enter to continue..." CLR_RESET);
    fflush(stdout);
    int c = getchar();
    if (c != '\n' && c != EOF) {
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

void rand_seed(void) {
    srand((unsigned int)time(NULL));
}

void std_header(const char *header) {
    enable_ansi_windows();
    printf(CLR_CYAN CLR_BOLD "==================================================\n");
    printf("              %s\n", header ? header : "RACING MANIA");
    printf("==================================================" CLR_RESET "\n");
}

void std_overview(const GameData *gamedata) {
    if (gamedata == NULL) return;
    enable_ansi_windows();
    const Racer *r = &gamedata->trainee;
    const Date *d = &gamedata->date;

    printf(CLR_BOLD "Racer: " CLR_RESET CLR_CYAN "%s" CLR_RESET
           "   |   " CLR_BOLD "Turn %d" CLR_RESET " (" CLR_YELLOW "%s %s - %s" CLR_RESET ")\n",
           r->name, d->turn, d->char_biweek, d->char_month, d->char_year);
    printf(CLR_GREEN "Energy: %d/%d" CLR_RESET
           "   |   " CLR_MAGENTA "Mood: %d/7" CLR_RESET
           "   |   " CLR_YELLOW "Cash: $%d" CLR_RESET "\n",
           r->current_energy, r->max_energy, r->mood, gamedata->trainer.cash);
    printf("Spe: " CLR_BOLD "%d" CLR_RESET
           "   Sta: " CLR_BOLD "%d" CLR_RESET
           "   Pow: " CLR_BOLD "%d" CLR_RESET
           "   Guts: " CLR_BOLD "%d" CLR_RESET
           "   Wit: " CLR_BOLD "%d" CLR_RESET "\n",
           r->speed, r->stamina, r->power, r->guts, r->wit);
    printf("--------------------------------------------------\n");
}

void std_prompt(const char *prompt, int min, int max) {
    printf(CLR_YELLOW "Enter %s (%d-%d): " CLR_RESET,
           prompt ? prompt : "Choice", min, max);
    fflush(stdout);
}

void std_status_msg(int min, int max, InputStatus status) {
    switch (status) {
        case IntInvalidNotInteger:
            printf(CLR_RED "[ERROR: Input must be a whole number!]\n" CLR_RESET);
            break;
        case IntInvalidTooLow:
            printf(CLR_RED "[ERROR: Input must be at least %d!]\n" CLR_RESET, min);
            break;
        case IntInvalidTooHigh:
            printf(CLR_RED "[ERROR: Input must be at most %d!]\n" CLR_RESET, max);
            break;
        case IntEOF:
            printf(CLR_RED "[ERROR: End of input.]\n" CLR_RESET);
            break;
        default:
            break;
    }
}

void std_get_int(int min, int max, MenuInputs *input, GameData *gamedata,
                 MenuDisplayFn display, StatusMsgFn status_msg) {
    if (input == NULL) return;
    while (1) {
        int val = 0;
        InputStatus st = (InputStatus)input_integer(min, max, &val);
        input->type = InputInt;
        input->status = st;
        input->choice = val;

        if (st == IntValid) {
            return;
        }

        clear_screen();
        if (display) {
            display(min, max, gamedata, input);
        }
        if (status_msg) {
            status_msg(min, max, st);
        }
        std_prompt("Integer", min, max);
    }
}
