#pragma once
#include "background.h"
#include "gifts.h"
#include "player.h"
#include "windowManager.h"

enum class GameState {
    MENU,
    PLAYING,
    DEAD,
    TIMEOUT
};

class Core {
    public:
        Core(const char *title);
        void update(float dt);
        void draw() const;

    private:
        WindowManager window;
        Background background;
        Player player;
        Gifts gifts;
        int score = 0;
        float scoreSize = 1;
        GameState state = GameState::MENU;
        float timeStarted;
};