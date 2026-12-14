#include "background.h"
#include <vector>
#include "raylib.h"
#include "raymath.h"

Snowflake::Snowflake(Texture2D texture) {
    rootX = GetRandomValue(0, GetScreenWidth());
    timeCreated = GetTime();
    this->texture = texture;
}
void Snowflake::draw(float time) const {
    int posX = int(50*sin(rootX*100 + time)) + rootX;
    int posY = (int(time*50) + rootX*919) % (GetScreenHeight()+100)-50;
    DrawTextureEx(texture, {float(posX), float(posY)}, 0, 4, WHITE);
}

Background::Background() {
    backgroundTexture = LoadTexture("assets/background.png");
    backgroundTextureRatio = backgroundTexture.width / backgroundTexture.height;

    snowflake0 = LoadTexture("assets/snow0.png");
    snowflake1 = LoadTexture("assets/snow1.png");
    for (int i = 0; i < 550; i++)
        snowflakes.emplace_back(GetRandomValue(0, 1) == 0 ? snowflake0 : snowflake1);
}

Background::~Background() {
    UnloadTexture(backgroundTexture);
    UnloadTexture(snowflake0);
    UnloadTexture(snowflake1);
}

void Background::draw() const {
    const float windowWidth = float(GetScreenWidth());
    const float windowHeight = float(GetScreenHeight());
    const float windowRatio = windowWidth / windowHeight;
    float scale;
    if (backgroundTextureRatio > windowRatio) scale = windowHeight / backgroundTexture.height;
    else scale = windowWidth / backgroundTexture.width;
    DrawTextureEx(backgroundTexture, {0, 0}, 0, scale, WHITE);

    float time = GetTime();
    for (const Snowflake snowflake : snowflakes)
        snowflake.draw(time);
}