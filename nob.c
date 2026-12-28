#define NOB_IMPLEMENTATION
#include "./thirdparty/nob.h"

#define BUILD_FOLDER      "build/"
#define SRC_FOLDER        "src/"
#define THIRDPARTY_FOLDER "thirdparty/"

void cc(Cmd *cmd)
{
    cmd_append(cmd, "clang");
    cmd_append(cmd, "-Wall");
    cmd_append(cmd, "-Wextra");
    cmd_append(cmd, "-Wswitch-enum");
    cmd_append(cmd, "-I"THIRDPARTY_FOLDER"raylib/include/");
    cmd_append(cmd, "-I"THIRDPARTY_FOLDER);
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    bool run = false;

    if (!mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    Cmd cmd = {0};
    Procs procs = {0};

    cc(&cmd);
    cmd_append(&cmd, "-o", BUILD_FOLDER"game.o");
    cmd_append(&cmd, "-c");
    cmd_append(&cmd, SRC_FOLDER"game.c");
    if (!cmd_run(&cmd)) return 1;

    cc(&cmd);
    cmd_append(&cmd, "-o", BUILD_FOLDER"sdl_main");
    cmd_append(&cmd, SRC_FOLDER"sdl_main.c");
    cmd_append(&cmd, BUILD_FOLDER"game.o");
    cmd_append(&cmd, "-lSDL2");
    cmd_append(&cmd, "-lSDL2_ttf");
    cmd_append(&cmd, "-lm");
    if (!cmd_run(&cmd, .async = &procs)) return 1;

    cc(&cmd);
    cmd_append(&cmd, "-o", BUILD_FOLDER"raylib_main");
    cmd_append(&cmd, SRC_FOLDER"raylib_main.c");
    cmd_append(&cmd, BUILD_FOLDER"game.o");
    cmd_append(&cmd, "-L./thirdparty/raylib/lib/");
    cmd_append(&cmd, "-lraylib");
    cmd_append(&cmd, "-lm");
    if (!cmd_run(&cmd, .async = &procs)) return 1;

    cc(&cmd);
    cmd_append(&cmd, "-Os");
    cmd_append(&cmd, "-fno-builtin");
    cmd_append(&cmd, "-Wall");
    cmd_append(&cmd, "-Wextra");
    cmd_append(&cmd, "-Wswitch-enum");
    cmd_append(&cmd, "--target=wasm32");
    cmd_append(&cmd, "--no-standard-libraries");
    cmd_append(&cmd, "-Wl,--export=game_init");
    cmd_append(&cmd, "-Wl,--export=game_render");
    cmd_append(&cmd, "-Wl,--export=game_update");
    cmd_append(&cmd, "-Wl,--export=game_info");
    cmd_append(&cmd, "-Wl,--export=game_keydown");
    cmd_append(&cmd, "-Wl,--no-entry");
    cmd_append(&cmd, "-Wl,--allow-undefined");
    // We intentionally spit out game.wasm blob in the root of the project
    // to make it easier to host using GitHub Pages.
    cmd_append(&cmd, "-o", "game.wasm");
    cmd_append(&cmd, SRC_FOLDER"game.c");
    if (!cmd_run(&cmd, .async = &procs)) return 1;

    if (!procs_flush(&procs)) return 1;

    cmd_append(&cmd, "zip");
    cmd_append(&cmd, "-r");
    cmd_append(&cmd, BUILD_FOLDER"smooth-snake");
    cmd_append(&cmd, "index.html");
    cmd_append(&cmd, "wasm_main.js");
    cmd_append(&cmd, "game.wasm");
    cmd_append(&cmd, "fonts");
    if (!cmd_run(&cmd)) return 1;

    if (run) {
        cmd_append(&cmd, BUILD_FOLDER"sdl_main");
        if (!cmd_run(&cmd)) return 1;
    }

    return 0;
}
