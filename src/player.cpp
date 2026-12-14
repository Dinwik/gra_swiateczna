#include "player.h"
#include "raylib.h"
#include "raymath.h"

Player::Player() {
    idleTexture = LoadTexture("assets/idle.png");
    walkTexture = LoadTexture("assets/walk.png");
    jumpTexture = LoadTexture("assets/jump.png");

    direction = 1;
    state = State::IDLE;
}

Player::~Player() {
    UnloadTexture(idleTexture);
    UnloadTexture(walkTexture);
    UnloadTexture(jumpTexture);
}

void Player::update(float dt) {
    const float moveX = (isRightKeDown() - isLeftKeyDown()) * walkSpeed*dt;

    switch (state) {
        case State::IDLE:
            if (moveX != 0) state = State::WALK;
            if (isJumpKeyDown()) {state = State::JUMP; verticalVelocity = -jumpForce;}
            break;
        case State::WALK:
            if (moveX == 0) state = State::IDLE;
            if (isJumpKeyDown()) {state = State::JUMP; verticalVelocity = -jumpForce;}
            break;
        case State::JUMP:
            verticalVelocity += gravityForce*dt;
            if (position.y >= 0) {verticalVelocity = 0; position.y = 0; state = State::WALK;}
            break;
    }

    if (moveX > 0) direction = 1;
    if (moveX < 0) direction = -1;

    position.x += moveX;
    position.y += verticalVelocity*dt;

    if (position.x < 0) position.x = 0;
    if (position.x + textureScale > GetScreenWidth()) position.x = GetScreenWidth() - textureScale;
}

void Player::draw() const {
    const Texture2D &texture = (state == State::IDLE) ? idleTexture
                             : (state == State::WALK) ? walkTexture
                             : jumpTexture;

    const int textureWidth = texture.width;
    const int textureHeight = texture.height;
    const int frames = textureWidth / textureHeight;
    const int frameWidth = textureWidth / frames;
    const int frame = int(GetTime() * frameSpeed)%frames;
    const Rectangle source = {float(frame)*frameWidth, 0, direction*float(frameWidth) - 1, float(textureHeight)};
    const Rectangle destination = {position.x, position.y + float(GetScreenHeight()) - textureScale - 25, textureScale, textureScale};
    DrawTexturePro(texture, source, destination, {0, 0}, 0, WHITE);
}

Rectangle Player::getPlayerRect() const {return {position.x + textureScale*0.25f, position.y + float(GetScreenHeight()) - textureScale, textureScale*0.5, textureScale*0.85};}

void Player::reset() {
    position = {float(GetScreenWidth()/2), 0};
}

bool Player::isJumpKeyDown() const {return IsKeyDown(KEY_W) || IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_UP);}
bool Player::isLeftKeyDown() const {return IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);}
bool Player::isRightKeDown() const {return IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);}