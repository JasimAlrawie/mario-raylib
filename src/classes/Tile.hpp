#pragma once

#include <raylib.h>
#include <memory>
#include "classes/Sprite.hpp"

class Tile {
public:
    std::shared_ptr<Sprite> sprite = nullptr;
    bool hasRect = false;
    bool isBrick = false;
    Rectangle rect{};

    Tile() = default;
    Tile(std::shared_ptr<Sprite> sprite_, bool hasRect_, Rectangle rect_ = {}, bool isBrick_ = false);

    void drawRect() const;
};
