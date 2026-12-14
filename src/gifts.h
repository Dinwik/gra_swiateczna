#pragma once
#include <vector>
#include "raylib.h"

struct Gift {
    Vector2 position;
    int texture;
};


class Gifts {
    public:
        Gifts();
        ~Gifts();
        void update(float dt, Rectangle playerRect);
        void draw() const;
        int getScore() const;
        void reset();
        bool isDead() const;

    private:
        Texture2D textures;
        std::vector<Gift> gifts;
        int textureWidth;
        int textureHeight;
        int textureCount;

        static constexpr float fallSpeed = 512;
        static constexpr float textureScale = 128;

        int score = 0;
        bool died = false;
};