#pragma once

#include <raylib.h>
#include "entities/EntityBase.hpp"
#include "entities/Item.hpp"

class Sprites;
class SoundManager;
class Dashboard;

class CoinBrick : public EntityBase {
public:
    Sprites* sprites = nullptr;
    Texture2D image{};
    SoundManager* sound = nullptr;
    Dashboard* dashboard = nullptr;
    Item item;

    CoinBrick(Sprites* sprites_, float x, float y, SoundManager* sound_, Dashboard* dashboard_, float gravity_ = 0.0f);
    void update(Camera2DGame& cam) override;
};
