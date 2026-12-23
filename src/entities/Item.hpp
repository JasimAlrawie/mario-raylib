#pragma once

#include "classes/Animation.hpp"
#include "classes/Maths.hpp"

class Sprites;
class Camera2DGame;
class SoundManager;
class Dashboard;

class Item {
public:
    Vec2D itemPos{};
    Vec2D itemVel{};
    Animation coinAnimation;
    bool soundPlayed = false;

    Item() = default;
    Item(Sprites* sprites, float x, float y);

    void spawnCoin(Camera2DGame& cam, SoundManager* sound, Dashboard* dashboard);
};
