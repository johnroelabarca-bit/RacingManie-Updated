#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#define GAME_VERSION "v0.3"
#define NAMESIZE 51
#define MAX_ENERGY 1000
#define MAX_MULT 10
#define MAX_RIVALS 50
#define MAX_TRACKS 30
#define DEBUG_MODE 1
#define LOAD_SUCCESS 0
#define LOAD_ERR_NULL -1
#define LOAD_ERR_MISSING -2
#define GAMELENGTH 72
#define RACES_PER_TURN 10
#define UNSET -1

typedef enum {
    SceneStartMenu,
    SceneStartCareer,
    SceneLoadCareer,
    SceneViewLeaderboard,
    SceneDebug,
    SceneBlackjack,
    SceneActionHub,
    SceneTrainingHub,
    SceneRaceHub,
    SceneEnding,
    SceneError,
    SceneExitGame,
    SceneTemplate
} GameState;

typedef enum {
    NotMandatory,
    Mandatory
} RaceEligibilityStatus;

typedef enum {
    IsCharacter,
    IsInteger
} IsWhat;

typedef enum {
    NumCurrentEnergy,
    NumMaxEnergy,
    NumMood,
    NumSpeed,
    NumStamina,
    NumPower,
    NumGuts,
    NumWit,
    NumSpeedMult,
    NumStaminaMult,
    NumPowerMult,
    NumGutsMult,
    NumWitMult,
    NumFrontrunnerAffinity,
    NumPacechaserAffinity,
    NumLatesurgerAffinity,
    NumEndcloserAffinity,
    NumDirtAffinity,
    NumTurfAffinity,
    NumSprintAffinity,
    NumMileAffinity,
    NumMediumAffinity,
    NumLongAffinity,
    NumFans,
    NumHasNightOwl,
    NumHasSlacker,
    NumHasSlowMetabolism,
    NumHasMigraine,
    NumHasDrySkin,
    NumHasPracticePoor,
    NumCash,
    NumDebt,
    NumDebtLimit,
    NumCreditScore,
    NumRaceTurnID,
    NumRaceSlotID
} Pass;

typedef enum {
    IntValid = 10,
    IntInvalidNotInteger = 11,
    IntInvalidTooLow = 12,
    IntInvalidTooHigh = 13,
    IntEOF = 19,
    CharValid = 20,
    CharTruncatedAndEmpty = 21,
    CharTruncated = 22,
    CharEmpty = 23,
    CharEOF = 29
} InputStatus;

typedef enum {
    InputInt = 1,
    InputChar = 2
} InputType;

typedef struct {
    int choice;
    char name[NAMESIZE];
    int confirm;
    InputType type;
    InputStatus status;
} MenuInputs;

typedef struct {
    char name[NAMESIZE];
    int is_trainee_named;
    int current_energy;
    int max_energy;
    int mood;
    int speed;
    int stamina;
    int power;
    int guts;
    int wit;
    float speed_multiplier;
    float stamina_multiplier;
    float power_multiplier;
    float guts_multiplier;
    float wit_multiplier;
    int frontrunner_affinity;
    int pacechaser_affinity;
    int latesurger_affinity;
    int endcloser_affinity;
    int dirt_affinity;
    int turf_affinity;
    int sprint_affinity;
    int mile_affinity;
    int medium_affinity;
    int long_affinity;
    int fans;
    int has_night_owl;
    int has_slacker;
    int has_slow_metabolism;
    int has_migraine;
    int has_dry_skin;
    int has_practice_poor;
} Racer;

typedef struct {
    char name[NAMESIZE];
    int is_trainer_named;
    int cash;
    int debt;
    int debt_limit;
    int credit_score;
    int raceslotid;
} Trainer;

typedef struct {
    int turn;
    int biweek;
    int month;
    int season;
    int year;
    char char_biweek[NAMESIZE];
    char char_month[NAMESIZE];
    char char_season[NAMESIZE];
    char char_year[NAMESIZE];
} Date;

typedef struct {
    int id;
    int elevation[30][2];
    int curve[30][2];
    int left_width[30][2];
    int right_width[30][2];
} TrackMapData;

typedef struct {
    char name[NAMESIZE];
    int id;
    int length;
    int ground;
    int prestige;
    int stamina_check;
    int power_check;
    int guts_check;
    int fan_requirement;
    int fan_reward;
    int race_requirement;
    int entered;
    int scheduled_turn[3];
} TrackMetaData;

typedef struct {
    char name[NAMESIZE];
    int popularity;
    int strategy;
    int racepower;
    int raceguts;
    int racewit;
    float meters_ran;
    float meters_left;
    float progress_percent;
    int final_rank;
    int final_time;
    float left_distance;
    float right_distance;
    float current_angle;
    float max_angle_change;
    float current_velocity;
    float max_velocity;
    float current_stamina;
    float max_stamina;
    float current_acceleration;
    float max_acc_change;
    float early_stamina_cost;
    float early_power_boost;
    float spurt_penalty_reduction;
    float spurt_velocity_boost;
    float spurt_max_velocity_boost;
    float spurt_max_acc_boost;
    float challenge_velocity_boost;
    float challenge_acc_boost;
    int is_late;
    int is_rushed;
} RaceRacerData;

typedef struct {
    int id;
    int elevation[2500];
    int curve[2500];
    int left_width[2500];
    int right_width[2500];
} TrackSimData;

typedef struct {
    RaceRacerData racer[20];
    TrackSimData tracksimdata;
    int condition;
} RaceSimData;

typedef struct {
    Racer trainee;
    Trainer trainer;
    Date date;
    Racer rival[MAX_RIVALS];
    TrackMetaData trackmetadata[MAX_TRACKS];
    TrackMetaData *sorted_metadata[GAMELENGTH][RACES_PER_TURN];
    TrackMapData trackmapdata[MAX_TRACKS];
    TrackMapData *sorted_mapdata[GAMELENGTH][RACES_PER_TURN];
    int rain_chance;
} GameData;

typedef struct {
    int addmemberlater;
} Diagnostics;

void initialize_game(GameData *gamedata);
void increment_turn(Date *date);
void update_racer_stat(Racer *racer, Pass stat_type, float modifier);
void update_trainer_stat(Trainer *trainer, Pass stat_type, int modifier);
void update_racer_name(Racer *racer, const char *input);
void update_trainer_name(Trainer *trainer, const char *input);
void reset_inputs(MenuInputs *inputs);
int input_integer(int min, int max, int *input);
int input_character(char *input);
int clamp(int value, int low, int high);
int round_up(float input);
void metadata_compiler(GameData *gamedata);
void mapdata_compiler(GameData *gamedata);
void rival_compiler(GameData *gamedata);
int load_track_metadata(TrackMetaData *meta, int i);
int load_track_mapdata(TrackMapData *map, int i);
int load_racer_rival(Racer *rival, int i);

#endif
