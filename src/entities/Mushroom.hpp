#pragma once

#include "classes/Animation.hpp"
#include "classes/Collider.hpp"
#include "classes/EntityCollider.hpp"
#include "classes/Maths.hpp"
#include "entities/EntityBase.hpp"
#include "traits/LeftRightWalkTrait.hpp"

class Sprites;
class Level;
class SoundManager;
class Dashboard;

class RedMushroom : public EntityBase {
public:
    Sprites* sprites = nullptr;
    Animation animation;
    LeftRightWalkTrait leftrightTrait;
    Dashboard* dashboard = nullptr;
    Collider collision;
    EntityCollider entityCollider;
    Level* levelObj = nullptr;
    SoundManager* sound = nullptr;
    Vec2D textPos{0.0f, 0.0f};

    RedMushroom(Sprites* sprites_, float x, float y, Level* level_, SoundManager* sound_);
    void update(Camera2DGame& cam) override;
    bool isRedMushroom() const override { return true; }

private:
    void drawRedMushroom(Camera2DGame& cam);
    void onDead(Camera2DGame& cam);
    void setPointsTextStartPosition(float x, float y);
    void movePointsTextUpAndDraw(Camera2DGame& cam);
};
