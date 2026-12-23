#pragma once

#include <raylib.h>
#include <vector>

class Animation {
public:
    std::vector<Texture2D> images;
    int timer = 0;
    int index = 0;
    Texture2D image{};
    Texture2D idleSprite{};
    Texture2D airSprite{};
    int deltaTime = 7;

    Animation() = default;
    Animation(std::vector<Texture2D> images_,
              Texture2D idleSprite_ = {},
              Texture2D airSprite_ = {},
              int deltaTime_ = 7);

    void update();
    void idle();
    void inAir();
};
