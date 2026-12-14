#include "windowManager.h"
#include "raylib.h"

WindowManager::WindowManager(const char *title) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(850, 450, title);
    SetTargetFPS(10000);
    SetExitKey(KEY_NULL);
    InitAudioDevice();

    handleFullscreen();
}

WindowManager::~WindowManager() {
    CloseAudioDevice();
    CloseWindow();
}

void WindowManager::update() {
    if (IsKeyPressed(KEY_F11)) {
        fullscreen = !fullscreen;
        handleFullscreen();
    }
}

void WindowManager::handleFullscreen() {
    if (fullscreen) {
        windowedSize = {float(GetScreenWidth()), float(GetScreenHeight())};
        windowedPosition = GetWindowPosition();

        SetWindowState(FLAG_WINDOW_UNDECORATED);

        const int monitor = GetCurrentMonitor();
        SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
        SetWindowPosition(0, 0);
    } else {
        SetWindowSize(windowedSize.x, windowedSize.y);
        SetWindowPosition(windowedPosition.x, windowedPosition.y);

        ClearWindowState(FLAG_WINDOW_UNDECORATED);
    }
}