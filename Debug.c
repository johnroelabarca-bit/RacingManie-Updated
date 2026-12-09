#include "GameHeaders.h"
#include <stdio.h>

int main_debug_menu(GameData *gamedata) {
    clear_screen();
    std_header("Debug & Options");
    if (gamedata != NULL) {
        std_overview(gamedata);
        printf("Loaded tracks (MAX_TRACKS=%d): ", MAX_TRACKS);
        int count = 0;
        for (int i = 0; i < MAX_TRACKS; i++) {
            if (gamedata->trackmetadata[i].id != 0) count++;
        }
        printf("%d active\n", count);
    }
    pause_enter();
    return SceneStartMenu;
}
