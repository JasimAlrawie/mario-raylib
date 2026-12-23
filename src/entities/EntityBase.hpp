#pragma once

#include <raylib.h>
#include <string>
#include "classes/Maths.hpp"

class Camera2DGame;

enum class AliveState {
    Alive,
    Dead,
    Removed // mirrors Python's None
};

class EntityBase {
public:
    Vec2D vel{};
    Rectangle rect{};
    float gravity = 0.0f;
    AliveState alive = AliveState::Alive;
    bool active = true;
    bool bouncing = false;
    bool triggered = false;
    float timeAfterDeath = 5.0f;
    float timer = 0.0f;
    std::string type = "";
    bool onGround = false;
    bool obeyGravity = true;

    EntityBase(float x, float y, float gravity_);
    virtual ~EntityBase() = default;

    void applyGravity();
    virtual void update(Camera2DGame& /*cam*/) {}
    virtual void updateTraits() {}
    virtual void resetJumpAndBounce() {}
    virtual void onHeadHitTile(int /*row*/, int /*col*/) {}
    virtual void onFallOutOfBounds();
    virtual bool isKoopa() const { return false; }
    virtual bool isRedMushroom() const { return false; }
    virtual void setWalkDirection(int /*dir*/) {}
    virtual void setWalkSpeed(float /*speed*/) {}

    Vec2D getPosIndex() const;
    Vec2D getPosIndexAsFloat() const;
};
