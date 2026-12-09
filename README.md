# Racing Mania (Cleaned Starter Build)

A modular C console game with ANSI colors, box-drawing UI helpers, input validation, track/rival data loaders, and a starter `main.c` scene loop so you can compile and run immediately.

## Compile & Run (MinGW / GCC)

```bash
gcc -Wall -Wextra -std=c99 *.c -lm -o RacingMania.exe
./RacingMania.exe
```

## Folder Structure

- `GameHeaders.h` — Master header including project headers, ANSI color macros, and shared UI/action declarations.
- `DataManager.h` & `DataManager.c` — Core structs (`GameData`, `Racer`, `Trainer`, `Date`, `TrackMetaData`, `TrackMapData`), input helpers, stat updaters, and track/rival loaders.
- `GenericFunctions.h` & `GenericFunctions.c` — Console UI helpers (`clear_screen`, `std_header`, `std_overview`, `std_prompt`, `std_status_msg`, `std_get_int`, `getflush`, `rand_seed`).
- `TurnManagers.h`, `TurnActionManager.c`, `TurnTransitionManager.c` — Action dispatch (`DoAction`) and turn transition/date progression.
- `ActionHub.c` & `Debug.c` — Action Hub menu (with `max = 7` fixed) and debug menu.
- `main.c` — Application entry point and scene loop.
- `tracks/` & `rivals/` — Sample track metadata, track map data, and rival files.
