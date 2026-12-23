#pragma once

class Mario;

class JumpTrait {
public:
    float verticalSpeed = -14.5f;
    float jumpHeight = 168.0f;
    Mario* entity = nullptr;
    float initialHeight = 384.0f;
    float deaccelerationHeight = 0.0f;

    JumpTrait() = default;
    explicit JumpTrait(Mario* entity_);

    void jump(bool jumping);
    void reset();
};
