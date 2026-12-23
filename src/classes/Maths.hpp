#pragma once

struct Vec2D {
    float x = 0.0f;
    float y = 0.0f;

    Vec2D() = default;
    Vec2D(float x_, float y_) : x(x_), y(y_) {}
};
