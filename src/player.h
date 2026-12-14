#pragma once
#include "raylib.h"

enum class State {
    IDLE,
    WALK,
    JUMP
};

class Player {
    public:
        Player();
        ~Player();
        void update(float dt);
        void draw() const;
        Rectangle getPlayerRect() const;
        void reset();

    private:
        Texture2D idleTexture;
        Texture2D walkTexture;
        Texture2D jumpTexture;

        Vector2 position{};
        float verticalVelocity = 0;
        int direction;
        static constexpr float walkSpeed = 1024;
        static constexpr float jumpForce = 1536;
        static constexpr float gravityForce = 4096;
        static constexpr float textureScale = 256;
        State state;
        float frameSpeed = 8;

        bool isJumpKeyDown() const;
        bool isLeftKeyDown() const;
        bool isRightKeDown() const;
};