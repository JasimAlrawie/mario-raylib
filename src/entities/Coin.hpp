#pragma once

#include "classes/Animation.hpp"
#include "entities/EntityBase.hpp"

class Sprites;

class Coin : public EntityBase {
public:
    Sprites* sprites = nullptr;
    Animation animation;

    Coin(Sprites* sprites_, float x, float y, float gravity_ = 0.0f);
    void update(Camera2DGame& cam) override;
};
