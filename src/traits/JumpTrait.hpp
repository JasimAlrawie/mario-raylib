#pragma once

class Mario;

class JumpTrait {
public:
    float verticalSpeed = -12.0f;
    float jumpHeight = 120.0f;
    Mario* entity = nullptr;
    float initialHeight = 384.0f;
    float deaccelerationHeight = 0.0f;

    JumpTrait() = default;
    explicit JumpTrait(Mario* entity_);

    void jump(bool jumping);
    void reset();
};
