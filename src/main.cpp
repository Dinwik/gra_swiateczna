#include "raylib.h"
#include "core.h"

int main() {
    Core core("skacz dziadem i zbieraj prezenty");

    while (!(WindowShouldClose())) {
        core.update(GetFrameTime());

        BeginDrawing();
            core.draw();
        EndDrawing();
    }
    return 0;
}
