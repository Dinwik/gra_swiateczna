#include "gifts.h"
#include <vector>
#include "raylib.h"

Gifts::Gifts() {
    textures = LoadTexture("assets/gifts.png");
    textureWidth = textures.height;
    textureHeight = textures.height;
    textureCount = textures.width / textureWidth;
}

Gifts::~Gifts() {UnloadTexture(textures);}

void Gifts::update(float dt, Rectangle playerRect) {
    if (GetRandomValue(0, 0.4/dt) == 0)
        gifts.push_back(Gift{
            {float(GetRandomValue(0, GetScreenWidth() - textureScale)), 0},
            GetRandomValue(0, textureCount - 1)
        });

    std::vector<Gift> giftsNew;
    for (Gift gift : gifts) {
        bool collected = GetCollisionRec({gift.position.x, gift.position.y, textureScale, textureScale}, playerRect).width != 0;
        if (collected) {
            if (gift.texture == 5) {died = true; giftsNew.push_back(gift);}
            else score++;
        }
        else if (gift.position.y < GetScreenHeight()) {
            gift.position.y += fallSpeed*dt;
            giftsNew.push_back(gift);
        }
    }
    gifts = giftsNew;
}

void Gifts::draw() const {
    for (Gift gift : gifts) {
        const Rectangle source = {float(gift.texture)*textureWidth, 0, float(textureWidth) - 1, float(textureHeight)};
        const Rectangle destination = {gift.position.x, gift.position.y, textureScale, textureScale};
        DrawTexturePro(textures, source, destination, {0, 0}, 0, WHITE);
    }
}

int Gifts::getScore() const {return score;}

void Gifts::reset() {
    score = 0;
    gifts.clear();
    died = false;
}

bool Gifts::isDead() const {return died;}