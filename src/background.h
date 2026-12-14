#pragma once
#include <vector>
#include "raylib.h"

struct Snowflake {
    public:
        Snowflake(Texture2D texture);
        void draw(float time) const;

    private:
        int rootX;
        float timeCreated;
        Texture2D texture;
};

class Background {
    public:
        Background();
        ~Background();
        void draw() const;

    private:
        Texture2D backgroundTexture;
        float backgroundTextureRatio;

        std::vector<Snowflake> snowflakes;
        Texture2D snowflake0;
        Texture2D snowflake1;
};