#include "GameHeaders.h"
#include <stdio.h>

typedef enum {
    TEMP = 0,
    Training,
    Rest,
    Infirmary,
    Recreation,
    Finance,
    Racing,
    MainMenu
} CHOICES;

static int execute(int choice, GameData *gamedata);
static void display(int min, int max, GameData *gamedata, MenuInputs *input);

int main_action_hub_menu(GameData *gamedata) {
    int min = 1, max = 7;
    MenuInputs input;
    reset_inputs(&input);

    clear_screen();
    display(min, max, gamedata, &input);
    std_get_int(min, max, &input, gamedata, display, std_status_msg);
    return execute(input.choice, gamedata);
}

static int execute(int choice, GameData *gamedata) {
    switch (choice) {
        case Training:
            DoAction(gamedata, DoTrain);
            return SceneActionHub;
        case Rest:
            DoAction(gamedata, DoRest);
            return SceneActionHub;
        case Infirmary:
            DoAction(gamedata, DoInfirmary);
            return SceneActionHub;
        case Recreation:
            DoAction(gamedata, DoRecreation);
            return SceneActionHub;
        case Finance:
            clear_screen();
            std_header("Finance Desk");
            std_overview(gamedata);
            printf(CLR_YELLOW "Cash: $%d | Debt: $%d / $%d | Credit Score: %d\n" CLR_RESET,
                   gamedata->trainer.cash, gamedata->trainer.debt,
                   gamedata->trainer.debt_limit, gamedata->trainer.credit_score);
            pause_enter();
            return SceneActionHub;
        case Racing:
            DoAction(gamedata, DoRace);
            return SceneActionHub;
        case MainMenu:
            return SceneStartMenu;
        default:
            printf("\n" CLR_RED "[Error: No code to execute. Check execute() or min and max?]\n" CLR_RESET);
            return SceneError;
    }
}

static void display(int min, int max, GameData *gamedata, MenuInputs *input) {
    (void)input;
    std_header("Action Hub");
    std_overview(gamedata);
    printf(CLR_BOLD "Where to go:\n" CLR_RESET);
    printf("  1. Training\n");
    printf("  2. Rest\n");
    printf("  3. Infirmary\n");
    printf("  4. Recreation\n");
    printf("  5. Finance\n");
    printf("  6. Race\n");
    printf("  7. Main Menu\n");
    std_prompt("Integer", min, max);
}
