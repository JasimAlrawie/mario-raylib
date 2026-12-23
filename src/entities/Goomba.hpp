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

class Goomba : public EntityBase {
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

    Goomba(Sprites* sprites_, float x, float y, Level* level_, SoundManager* sound_);
    void update(Camera2DGame& cam) override;
    void setWalkDirection(int dir) override { leftrightTrait.direction = dir; }
    void setWalkSpeed(float speed) override { leftrightTrait.speed = speed; }

private:
    void drawGoomba(Camera2DGame& cam);
    void onDead(Camera2DGame& cam);
    void drawFlatGoomba(Camera2DGame& cam);
    void setPointsTextStartPosition(float x, float y);
    void movePointsTextUpAndDraw(Camera2DGame& cam);
    void checkEntityCollision();
    void onCollisionWithMob(EntityBase* mob, const CollisionState& state);
};
