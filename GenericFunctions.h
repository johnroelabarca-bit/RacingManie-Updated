#ifndef GENERICFUNCTIONS_H
#define GENERICFUNCTIONS_H

#include "DataManager.h"

#define CLR_RESET   "\033[0m"
#define CLR_BOLD    "\033[1m"
#define CLR_RED     "\033[31m"
#define CLR_GREEN   "\033[32m"
#define CLR_YELLOW  "\033[33m"
#define CLR_BLUE    "\033[34m"
#define CLR_MAGENTA "\033[35m"
#define CLR_CYAN    "\033[36m"

typedef void (*MenuDisplayFn)(int min, int max, GameData *gamedata, MenuInputs *input);
typedef void (*StatusMsgFn)(int min, int max, InputStatus status);

void clear_screen(void);
void getflush(void);
void pause_enter(void);
void rand_seed(void);
void std_header(const char *header);
void std_overview(const GameData *gamedata);
void std_prompt(const char *prompt, int min, int max);
void std_status_msg(int min, int max, InputStatus status);
void std_get_int(int min, int max, MenuInputs *input, GameData *gamedata,
                 MenuDisplayFn display, StatusMsgFn status_msg);

#endif
