#pragma once

#include <raylib.h>
#include <memory>
#include "classes/Animation.hpp"

class Sprite {
public:
    Texture2D image{};
    bool colliding = false;
    std::shared_ptr<Animation> animation = nullptr;
    bool redrawBackground = false;

    Sprite() = default;
    Sprite(Texture2D image_,
           bool colliding_,
           std::shared_ptr<Animation> animation_ = nullptr,
           bool redrawBackground_ = false);

    void drawSprite(float x, float y);
};
