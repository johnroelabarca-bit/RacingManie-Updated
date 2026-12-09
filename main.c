#include "GameHeaders.h"
#include <stdio.h>

int main(void) {
    rand_seed();

    GameData gamedata;
    initialize_game(&gamedata);

    GameState current_scene = SceneActionHub;

    while (current_scene != SceneExitGame) {
        switch (current_scene) {
            case SceneStartMenu:
            case SceneActionHub:
                current_scene = (GameState)main_action_hub_menu(&gamedata);
                break;
            case SceneDebug:
                current_scene = (GameState)main_debug_menu(&gamedata);
                break;
            case SceneError:
                printf(CLR_RED "\nA scene error occurred. Returning to Action Hub...\n" CLR_RESET);
                pause_enter();
                current_scene = SceneActionHub;
                break;
            default:
                current_scene = SceneActionHub;
                break;
        }
    }

    clear_screen();
    printf(CLR_CYAN CLR_BOLD "Thanks for playing Racing Mania!\n" CLR_RESET);
    return 0;
}
