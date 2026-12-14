#include "core.h"
#include <string>
#include "raymath.h"
#include "background.h"
#include "gifts.h"
#include "player.h"
#include "windowManager.h"

Core::Core(const char *title):
    window(title) {}

void Core::update(float dt) {
    window.update();
    if (state == GameState::PLAYING) {
        player.update(dt);
        gifts.update(dt, player.getPlayerRect());
    }

    scoreSize = Lerp(scoreSize, 1, 5*dt);
    int newScore = gifts.getScore();
    if (newScore != score) {
        score = newScore;
        scoreSize = 1.5;
    }
    if (gifts.isDead()) state = GameState::DEAD;

    if (IsKeyPressed(KEY_R)) {
        state = GameState::MENU;
        player.reset();
        gifts.reset();
    }

    if (state == GameState::MENU) {
        if (IsKeyPressed(KEY_SPACE)) {
            state = GameState::PLAYING;
            timeStarted = GetTime();
        }
    }

    if (state == GameState::PLAYING && GetTime() - timeStarted >= 60) {
        state = GameState::TIMEOUT;
    }
}

void Core::draw() const {
    ClearBackground(BLACK);
    background.draw();
    player.draw();
    gifts.draw();

    const std::string scoreString = TextFormat("%i", score);
    int fontSize = 128 * scoreSize;
    DrawText(scoreString.c_str(), (GetScreenWidth() - MeasureText(scoreString.c_str(), fontSize))/2, 128, fontSize, WHITE);

    if (state == GameState::PLAYING) {
        const std::string timeString = TextFormat("%i", 60-int(GetTime() - timeStarted));
        fontSize = 64;
        DrawText(timeString.c_str(), (GetScreenWidth() - MeasureText(timeString.c_str(), fontSize))/2, 64, fontSize, WHITE);
    }

    if (state == GameState::DEAD) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {255, 0, 0, 64});
        std::string text = "UMARLES";
        int fontSize = 64;
        int textSize = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), (GetScreenWidth() - textSize) / 2, GetScreenHeight()/2, fontSize, WHITE);
    }

    if (state == GameState::MENU) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0, 0, 0, 64});
        std::string text = "Zbierz jak najwiecej prezentow w ciagu minuty, i uwazaj na bomby.\nKliknij spacje, aby rozpoczac.";
        int fontSize = 48;
        int textSize = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), (GetScreenWidth() - textSize) / 2, GetScreenHeight()/2, fontSize, WHITE);
    }

    if (state == GameState::TIMEOUT) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0, 0, 0, 64});
        const std::string timeString = TextFormat("W 60 sekund udalo ci sie zebrac %i prezentow.", score);
        fontSize = 64;
        DrawText(timeString.c_str(), (GetScreenWidth() - MeasureText(timeString.c_str(), fontSize))/2, GetScreenHeight()/2, fontSize, WHITE);
    }
}