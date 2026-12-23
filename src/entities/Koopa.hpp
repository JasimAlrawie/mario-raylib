#pragma once

#include "classes/Animation.hpp"
#include "classes/Collider.hpp"
#include "classes/EntityCollider.hpp"
#include "entities/EntityBase.hpp"
#include "traits/LeftRightWalkTrait.hpp"

class Sprites;
class Level;
class SoundManager;
class Dashboard;

class Koopa : public EntityBase {
public:
    Sprites* sprites = nullptr;
    Animation animation;
    LeftRightWalkTrait leftrightTrait;
    Dashboard* dashboard = nullptr;
    Collider collision;
    EntityCollider entityCollider;
    Level* levelObj = nullptr;
    SoundManager* sound = nullptr;

    Koopa(Sprites* sprites_, float x, float y, Level* level_, SoundManager* sound_);
    void update(Camera2DGame& cam) override;
    bool isKoopa() const override { return true; }
    void setWalkDirection(int dir) override { leftrightTrait.direction = dir; }
    void setWalkSpeed(float speed) override { leftrightTrait.speed = speed; }

private:
    void drawKoopa(Camera2DGame& cam);
    void shellBouncing(Camera2DGame& cam);
    void sleepingInShell(Camera2DGame& cam);
    void updateAlive(Camera2DGame& cam);
    void checkEntityCollision();
    void onCollisionWithMob(EntityBase* mob, const CollisionState& state);
};
