#pragma once
#include "raylib.h"

class WindowManager {
    public:
        WindowManager(const char *title);
        ~WindowManager();
        void update();

    private:
        Vector2 windowedSize = {850, 450};
        Vector2 windowedPosition = {0, 0};
        bool fullscreen = true;
        void handleFullscreen();
};