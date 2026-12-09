#ifndef TURNMANAGERS_H
#define TURNMANAGERS_H

#include "DataManager.h"

typedef enum {
    NOTHING = 0,
    TrainSpeed,
    TrainStamina,
    TrainPower,
    TrainGuts,
    TrainWit,
    ActionHub,
    DoTrain,
    DoRest,
    DoRecreation,
    DoInfirmary,
    DoRace
} Actions;

void DoAction(GameData *gamedata, Actions action);
void TurnTransition(GameData *gamedata);

#endif
