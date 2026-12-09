#include "GameHeaders.h"
#include <stdio.h>
#include <stdlib.h>

static void run_training(GameData *gamedata) {
    clear_screen();
    std_header("Training Session");
    std_overview(gamedata);

    if (gamedata->trainee.current_energy < 15) {
        printf(CLR_RED "Too low on energy to train safely! Try resting.\n" CLR_RESET);
        pause_enter();
        return;
    }

    int roll = (rand() % 6) + 1;
    update_racer_stat(&gamedata->trainee, NumCurrentEnergy, -15);
    update_racer_stat(&gamedata->trainee, NumSpeed, (float)(4 + roll));
    update_racer_stat(&gamedata->trainee, NumPower, 2.0f);

    printf(CLR_GREEN "Great session! %s gained +%d Speed and +2 Power (-15 Energy).\n" CLR_RESET,
           gamedata->trainee.name, 4 + roll);
    pause_enter();
    TurnTransition(gamedata);
}

static void run_rest(GameData *gamedata) {
    clear_screen();
    std_header("Rest & Recovery");
    std_overview(gamedata);

    int gained = 35 + (rand() % 26);
    update_racer_stat(&gamedata->trainee, NumCurrentEnergy, (float)gained);
    update_racer_stat(&gamedata->trainee, NumMood, 1.0f);

    printf(CLR_GREEN "%s rested well and recovered +%d Energy (+1 Mood)!\n" CLR_RESET,
           gamedata->trainee.name, gained);
    pause_enter();
    TurnTransition(gamedata);
}

static void run_recreation(GameData *gamedata) {
    clear_screen();
    std_header("Recreation Outing");
    std_overview(gamedata);

    update_racer_stat(&gamedata->trainee, NumMood, 2.0f);
    update_racer_stat(&gamedata->trainee, NumCurrentEnergy, 15.0f);
    update_trainer_stat(&gamedata->trainer, NumCash, -50);

    printf(CLR_MAGENTA "%s enjoyed a fun outing! (+2 Mood, +15 Energy, -$50 Cash)\n" CLR_RESET,
           gamedata->trainee.name);
    pause_enter();
    TurnTransition(gamedata);
}

static void run_infirmary(GameData *gamedata) {
    clear_screen();
    std_header("Infirmary Checkup");
    std_overview(gamedata);

    gamedata->trainee.has_night_owl = 0;
    gamedata->trainee.has_slacker = 0;
    gamedata->trainee.has_slow_metabolism = 0;
    gamedata->trainee.has_migraine = 0;
    gamedata->trainee.has_dry_skin = 0;
    gamedata->trainee.has_practice_poor = 0;
    update_racer_stat(&gamedata->trainee, NumCurrentEnergy, 20.0f);

    printf(CLR_CYAN "%s completed a checkup at the infirmary and cleared active conditions! (+20 Energy)\n" CLR_RESET,
           gamedata->trainee.name);
    pause_enter();
    TurnTransition(gamedata);
}

static void run_race(GameData *gamedata) {
    clear_screen();
    std_header("Exhibition Race");
    std_overview(gamedata);

    Racer *r = &gamedata->trainee;
    int player_score = r->speed + r->stamina + r->power + r->guts + r->wit + (rand() % 80);
    int rival_score = 240 + (rand() % 110);

    update_racer_stat(r, NumCurrentEnergy, -20.0f);

    if (player_score >= rival_score) {
        update_racer_stat(r, NumFans, 500.0f);
        update_trainer_stat(&gamedata->trainer, NumCash, 300);
        printf(CLR_GREEN CLR_BOLD "1st PLACE! %s won the race! (+500 Fans, +$300 Cash, -20 Energy)\n" CLR_RESET,
               r->name);
    } else {
        update_racer_stat(r, NumFans, 150.0f);
        update_trainer_stat(&gamedata->trainer, NumCash, 100);
        printf(CLR_YELLOW "Finished strong against tough rivals! (+150 Fans, +$100 Cash, -20 Energy)\n" CLR_RESET);
    }

    pause_enter();
    TurnTransition(gamedata);
}

void DoAction(GameData *gamedata, Actions action) {
    if (gamedata == NULL) return;
    switch (action) {
        case DoTrain:
            run_training(gamedata);
            break;
        case DoRest:
            run_rest(gamedata);
            break;
        case DoRecreation:
            run_recreation(gamedata);
            break;
        case DoInfirmary:
            run_infirmary(gamedata);
            break;
        case DoRace:
            run_race(gamedata);
            break;
        case NOTHING:
        default:
            break;
    }
}
