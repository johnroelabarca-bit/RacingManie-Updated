#include "GameHeaders.h"
#include <ctype.h>
#include <direct.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void sort_metadata(GameData *gamedata);
static void match_data_id(GameData *gamedata);

void initialize_game(GameData *gamedata) {
    if (gamedata == NULL) return;
    memset(gamedata, 0, sizeof(GameData));

    gamedata->trainee = (Racer){
        .name = "Starlight Runner",
        .is_trainee_named = 1,
        .current_energy = 100,
        .max_energy = 100,
        .mood = 4,
        .speed = 50,
        .stamina = 50,
        .power = 50,
        .guts = 50,
        .wit = 50,
        .speed_multiplier = 1.0f,
        .stamina_multiplier = 1.0f,
        .power_multiplier = 1.0f,
        .guts_multiplier = 1.0f,
        .wit_multiplier = 1.0f,
        .frontrunner_affinity = 3,
        .pacechaser_affinity = 3,
        .latesurger_affinity = 3,
        .endcloser_affinity = 3,
        .dirt_affinity = 3,
        .turf_affinity = 3,
        .sprint_affinity = 3,
        .mile_affinity = 3,
        .medium_affinity = 3,
        .long_affinity = 3,
        .fans = 0,
        .has_night_owl = 0,
        .has_slacker = 0,
        .has_slow_metabolism = 0,
        .has_migraine = 0,
        .has_dry_skin = 0,
        .has_practice_poor = 0
    };

    gamedata->trainer = (Trainer){
        .name = "Coach Nova",
        .is_trainer_named = 1,
        .cash = 1000,
        .debt = 0,
        .debt_limit = 5000,
        .credit_score = 700,
        .raceslotid = UNSET
    };

    gamedata->date = (Date){
        .turn = 1,
        .biweek = 1,
        .month = 1,
        .season = 1,
        .year = 1
    };

    strncpy(gamedata->date.char_biweek, "Early", NAMESIZE - 1);
    gamedata->date.char_biweek[NAMESIZE - 1] = '\0';
    strncpy(gamedata->date.char_month, "Jan", NAMESIZE - 1);
    gamedata->date.char_month[NAMESIZE - 1] = '\0';
    strncpy(gamedata->date.char_season, "Winter", NAMESIZE - 1);
    gamedata->date.char_season[NAMESIZE - 1] = '\0';
    strncpy(gamedata->date.char_year, "Junior", NAMESIZE - 1);
    gamedata->date.char_year[NAMESIZE - 1] = '\0';

    gamedata->rain_chance = 15;

    metadata_compiler(gamedata);
    sort_metadata(gamedata);
    mapdata_compiler(gamedata);
    rival_compiler(gamedata);
}

void increment_turn(Date *date) {
    if (date == NULL) return;
    date->turn++;
    int t = date->turn;
    date->biweek = ((t - 1) % 2) + 1;
    date->month = (((t - 1) % 24) / 2) + 1;
    int m = date->month;
    date->season = ((m - 1) / 3) + 1;
    date->year = ((t - 1) / 24) + 1;
    if (date->year > 3) date->year = 3;

    const char *biweeks[] = {"ERROR", "Early", "Late"};
    const char *months[] = {
        "ERROR", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    const char *seasons[] = {"ERROR", "Winter", "Spring", "Summer", "Fall"};
    const char *years[] = {"ERROR", "Junior", "Classic", "Senior"};

    strncpy(date->char_biweek, biweeks[date->biweek], NAMESIZE - 1);
    date->char_biweek[NAMESIZE - 1] = '\0';
    strncpy(date->char_month, months[date->month], NAMESIZE - 1);
    date->char_month[NAMESIZE - 1] = '\0';
    strncpy(date->char_season, seasons[date->season], NAMESIZE - 1);
    date->char_season[NAMESIZE - 1] = '\0';
    strncpy(date->char_year, years[date->year], NAMESIZE - 1);
    date->char_year[NAMESIZE - 1] = '\0';
}

int clamp(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int round_up(float input) {
    if (input == 0.0f) return 0;
    return (input > 0.0f) ? (int)ceilf(input) : (int)floorf(input);
}

void update_racer_stat(Racer *racer, Pass stat_type, float modifier) {
    if (racer == NULL) return;
    int rounded = round_up(modifier);

    switch (stat_type) {
        case NumCurrentEnergy:
            racer->current_energy = clamp(racer->current_energy + rounded, 0, racer->max_energy);
            break;
        case NumMaxEnergy:
            racer->max_energy = clamp(racer->max_energy + rounded, 1, MAX_ENERGY);
            if (racer->current_energy > racer->max_energy) {
                racer->current_energy = racer->max_energy;
            }
            break;
        case NumMood:
            racer->mood = clamp(racer->mood + rounded, 0, 7);
            break;
        case NumSpeed:
            racer->speed = clamp(racer->speed + rounded, 0, 1200);
            break;
        case NumStamina:
            racer->stamina = clamp(racer->stamina + rounded, 0, 1200);
            break;
        case NumPower:
            racer->power = clamp(racer->power + rounded, 0, 1200);
            break;
        case NumGuts:
            racer->guts = clamp(racer->guts + rounded, 0, 1200);
            break;
        case NumWit:
            racer->wit = clamp(racer->wit + rounded, 0, 1200);
            break;
        case NumSpeedMult:
            racer->speed_multiplier = (float)clamp((int)(racer->speed_multiplier + modifier), 0, MAX_MULT);
            break;
        case NumStaminaMult:
            racer->stamina_multiplier = (float)clamp((int)(racer->stamina_multiplier + modifier), 0, MAX_MULT);
            break;
        case NumPowerMult:
            racer->power_multiplier = (float)clamp((int)(racer->power_multiplier + modifier), 0, MAX_MULT);
            break;
        case NumGutsMult:
            racer->guts_multiplier = (float)clamp((int)(racer->guts_multiplier + modifier), 0, MAX_MULT);
            break;
        case NumWitMult:
            racer->wit_multiplier = (float)clamp((int)(racer->wit_multiplier + modifier), 0, MAX_MULT);
            break;
        case NumFrontrunnerAffinity:
            racer->frontrunner_affinity = clamp(racer->frontrunner_affinity + rounded, 1, 7);
            break;
        case NumPacechaserAffinity:
            racer->pacechaser_affinity = clamp(racer->pacechaser_affinity + rounded, 1, 7);
            break;
        case NumLatesurgerAffinity:
            racer->latesurger_affinity = clamp(racer->latesurger_affinity + rounded, 1, 7);
            break;
        case NumEndcloserAffinity:
            racer->endcloser_affinity = clamp(racer->endcloser_affinity + rounded, 1, 7);
            break;
        case NumDirtAffinity:
            racer->dirt_affinity = clamp(racer->dirt_affinity + rounded, 1, 7);
            break;
        case NumTurfAffinity:
            racer->turf_affinity = clamp(racer->turf_affinity + rounded, 1, 7);
            break;
        case NumSprintAffinity:
            racer->sprint_affinity = clamp(racer->sprint_affinity + rounded, 1, 7);
            break;
        case NumMileAffinity:
            racer->mile_affinity = clamp(racer->mile_affinity + rounded, 1, 7);
            break;
        case NumMediumAffinity:
            racer->medium_affinity = clamp(racer->medium_affinity + rounded, 1, 7);
            break;
        case NumLongAffinity:
            racer->long_affinity = clamp(racer->long_affinity + rounded, 1, 7);
            break;
        case NumFans:
            racer->fans = clamp(racer->fans + rounded, 0, 999999999);
            break;
        case NumHasNightOwl:
            racer->has_night_owl = clamp(racer->has_night_owl + rounded, 0, 1);
            break;
        case NumHasSlacker:
            racer->has_slacker = clamp(racer->has_slacker + rounded, 0, 1);
            break;
        case NumHasSlowMetabolism:
            racer->has_slow_metabolism = clamp(racer->has_slow_metabolism + rounded, 0, 1);
            break;
        case NumHasMigraine:
            racer->has_migraine = clamp(racer->has_migraine + rounded, 0, 1);
            break;
        case NumHasDrySkin:
            racer->has_dry_skin = clamp(racer->has_dry_skin + rounded, 0, 1);
            break;
        case NumHasPracticePoor:
            racer->has_practice_poor = clamp(racer->has_practice_poor + rounded, 0, 1);
            break;
        default:
            break;
    }
}

void update_trainer_stat(Trainer *trainer, Pass stat_type, int modifier) {
    if (trainer == NULL) return;
    switch (stat_type) {
        case NumCash:
            trainer->cash = clamp(trainer->cash + modifier, 0, 100000);
            break;
        case NumDebt:
            trainer->debt = clamp(trainer->debt + modifier, 0, 100000);
            break;
        case NumDebtLimit:
            trainer->debt_limit = clamp(trainer->debt_limit + modifier, 0, 100000);
            break;
        case NumCreditScore:
            trainer->credit_score = clamp(trainer->credit_score + modifier, 0, 1000);
            break;
        case NumRaceSlotID:
            trainer->raceslotid = modifier;
            break;
        default:
            break;
    }
}

void update_racer_name(Racer *racer, const char *input) {
    if (racer == NULL || input == NULL) return;
    strncpy(racer->name, input, sizeof(racer->name) - 1);
    racer->name[sizeof(racer->name) - 1] = '\0';
}

void update_trainer_name(Trainer *trainer, const char *input) {
    if (trainer == NULL || input == NULL) return;
    strncpy(trainer->name, input, sizeof(trainer->name) - 1);
    trainer->name[sizeof(trainer->name) - 1] = '\0';
}

int input_integer(int min, int max, int *input) {
    if (input == NULL) return IntInvalidNotInteger;
    int pass = scanf("%d", input);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (pass == EOF) return IntEOF;
    if (pass == 0) return IntInvalidNotInteger;
    if (*input < min) return IntInvalidTooLow;
    if (*input > max) return IntInvalidTooHigh;
    return IntValid;
}

int input_character(char *input) {
    if (input == NULL) return CharEmpty;
    char temp[NAMESIZE] = {0};
    int truncated = 0, empty = 0;

    if (fgets(temp, sizeof(temp), stdin) == NULL) return CharEOF;

    if (strchr(temp, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        truncated = 1;
    }

    while (isspace((unsigned char)temp[0]) || (unsigned char)temp[0] == 0xA0) {
        memmove(temp, temp + 1, strlen(temp));
    }

    int i = (int)strlen(temp) - 1;
    while (i >= 0 && (isspace((unsigned char)temp[i]) || (unsigned char)temp[i] == 0xA0)) {
        i--;
    }
    temp[i + 1] = '\0';

    if (strlen(temp) == 0) empty = 1;

    strncpy(input, temp, NAMESIZE - 1);
    input[NAMESIZE - 1] = '\0';

    if (truncated && empty) return CharTruncatedAndEmpty;
    if (truncated) return CharTruncated;
    if (empty) return CharEmpty;
    return CharValid;
}

void reset_inputs(MenuInputs *inputs) {
    if (inputs == NULL) return;
    inputs->choice = 0;
    inputs->name[0] = '\0';
    inputs->type = InputInt;
    inputs->confirm = 0;
    inputs->status = IntValid;
}

void metadata_compiler(GameData *gamedata) {
    if (gamedata == NULL) return;
    if (DEBUG_MODE) {
        char cwd[260];
        if (_getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("Current working directory: %s\n", cwd);
        }
    }
    for (int i = 0; i < MAX_TRACKS; i++) {
        int result = load_track_metadata(gamedata->trackmetadata, i);
        if (DEBUG_MODE && result == LOAD_SUCCESS) {
            printf("Loaded tracks/track.%d.meta (%s)\n", i, gamedata->trackmetadata[i].name);
        }
    }
}

int load_track_metadata(TrackMetaData *meta, int i) {
    if (meta == NULL || i < 0 || i >= MAX_TRACKS) return LOAD_ERR_NULL;
    char path[64];
    snprintf(path, sizeof(path), "tracks/track.%d.meta", i);
    FILE *fp = fopen(path, "r");
    if (fp == NULL) return LOAD_ERR_MISSING;

    if (fgets(meta[i].name, sizeof(meta[i].name), fp) == NULL) {
        fclose(fp);
        return LOAD_ERR_MISSING;
    }
    meta[i].name[strcspn(meta[i].name, "\r\n")] = '\0';

    int scanned = fscanf(
        fp,
        "%d %d %d %d %d %d %d %d %d %d %d",
        &meta[i].id,
        &meta[i].length,
        &meta[i].ground,
        &meta[i].prestige,
        &meta[i].stamina_check,
        &meta[i].power_check,
        &meta[i].guts_check,
        &meta[i].fan_requirement,
        &meta[i].fan_reward,
        &meta[i].race_requirement,
        &meta[i].entered
    );
    (void)scanned;

    for (int t = 0; t < 3; t++) {
        if (fscanf(fp, "%d", &meta[i].scheduled_turn[t]) != 1) {
            meta[i].scheduled_turn[t] = 0;
        }
    }

    fclose(fp);
    return LOAD_SUCCESS;
}

static void sort_metadata(GameData *gamedata) {
    if (gamedata == NULL) return;
    for (int i = 0; i < MAX_TRACKS; i++) {
        TrackMetaData *track = &gamedata->trackmetadata[i];
        if (track->id == 0) continue;

        for (int s = 0; s < 3; s++) {
            int turn = track->scheduled_turn[s];
            if (turn < 1 || turn > GAMELENGTH) continue;
            int t = turn - 1;

            int duplicate = 0;
            for (int r = 0; r < RACES_PER_TURN; r++) {
                if (gamedata->sorted_metadata[t][r] == track) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate) continue;

            for (int e = 0; e < RACES_PER_TURN; e++) {
                if (gamedata->sorted_metadata[t][e] == NULL) {
                    gamedata->sorted_metadata[t][e] = track;
                    break;
                }
            }
        }
    }
}

void mapdata_compiler(GameData *gamedata) {
    if (gamedata == NULL) return;
    for (int i = 0; i < MAX_TRACKS; i++) {
        int result = load_track_mapdata(gamedata->trackmapdata, i);
        if (DEBUG_MODE && result == LOAD_SUCCESS) {
            printf("Loaded tracks/track.%d.map (id=%d)\n", i, gamedata->trackmapdata[i].id);
        }
    }
    match_data_id(gamedata);
}

int load_track_mapdata(TrackMapData *map, int i) {
    if (map == NULL || i < 0 || i >= MAX_TRACKS) return LOAD_ERR_NULL;
    char path[64];
    snprintf(path, sizeof(path), "tracks/track.%d.map", i);
    FILE *fp = fopen(path, "r");
    if (fp == NULL) return LOAD_ERR_MISSING;

    if (fscanf(fp, "%d", &map[i].id) != 1) {
        fclose(fp);
        return LOAD_ERR_MISSING;
    }

    for (int x = 0; x < 30; x++) {
        if (fscanf(fp, "%d %d", &map[i].elevation[x][0], &map[i].elevation[x][1]) != 2) break;
    }
    for (int x = 0; x < 30; x++) {
        if (fscanf(fp, "%d %d", &map[i].curve[x][0], &map[i].curve[x][1]) != 2) break;
    }
    for (int x = 0; x < 30; x++) {
        if (fscanf(fp, "%d %d", &map[i].left_width[x][0], &map[i].left_width[x][1]) != 2) break;
    }
    for (int x = 0; x < 30; x++) {
        if (fscanf(fp, "%d %d", &map[i].right_width[x][0], &map[i].right_width[x][1]) != 2) break;
    }

    fclose(fp);
    return LOAD_SUCCESS;
}

static void match_data_id(GameData *gamedata) {
    if (gamedata == NULL) return;
    for (int i = 0; i < MAX_TRACKS; i++) {
        TrackMetaData *meta = &gamedata->trackmetadata[i];
        TrackMapData *map = &gamedata->trackmapdata[i];
        if (meta->id == 0 || map->id == 0) continue;
        if (meta->id != map->id && DEBUG_MODE) {
            printf("Warning: track.%d.meta id=%d, track.%d.map id=%d\n", i, meta->id, i, map->id);
        }
    }
}

void rival_compiler(GameData *gamedata) {
    if (gamedata == NULL) return;
    for (int i = 0; i < MAX_RIVALS; i++) {
        int result = load_racer_rival(gamedata->rival, i);
        if (DEBUG_MODE && result == LOAD_SUCCESS) {
            printf("Loaded rivals/rival.%d (%s)\n", i, gamedata->rival[i].name);
        }
    }
}

int load_racer_rival(Racer *rival, int i) {
    if (rival == NULL || i < 0 || i >= MAX_RIVALS) return LOAD_ERR_NULL;
    char path[64];
    snprintf(path, sizeof(path), "rivals/rival.%d", i);
    FILE *fp = fopen(path, "r");
    if (fp == NULL) return LOAD_ERR_MISSING;

    if (fgets(rival[i].name, sizeof(rival[i].name), fp) == NULL) {
        fclose(fp);
        return LOAD_ERR_MISSING;
    }
    rival[i].name[strcspn(rival[i].name, "\r\n")] = '\0';

    fscanf(
        fp,
        "%d %d %d %d %d %d",
        &rival[i].mood,
        &rival[i].speed,
        &rival[i].stamina,
        &rival[i].power,
        &rival[i].guts,
        &rival[i].wit
    );

    fscanf(
        fp,
        "%f %f %f %f %f",
        &rival[i].speed_multiplier,
        &rival[i].stamina_multiplier,
        &rival[i].power_multiplier,
        &rival[i].guts_multiplier,
        &rival[i].wit_multiplier
    );

    fscanf(
        fp,
        "%d %d %d %d %d %d %d %d %d %d",
        &rival[i].frontrunner_affinity,
        &rival[i].pacechaser_affinity,
        &rival[i].latesurger_affinity,
        &rival[i].endcloser_affinity,
        &rival[i].dirt_affinity,
        &rival[i].turf_affinity,
        &rival[i].sprint_affinity,
        &rival[i].mile_affinity,
        &rival[i].medium_affinity,
        &rival[i].long_affinity
    );

    fclose(fp);
    return LOAD_SUCCESS;
}
