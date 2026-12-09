#include "GameHeaders.h"

void TurnTransition(GameData *gamedata) {
    if (gamedata == NULL) return;
    increment_turn(&gamedata->date);
}
