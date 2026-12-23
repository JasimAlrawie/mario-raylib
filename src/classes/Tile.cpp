#include "classes/Tile.hpp"

Tile::Tile(std::shared_ptr<Sprite> sprite_, bool hasRect_, Rectangle rect_)
    : sprite(std::move(sprite_)), hasRect(hasRect_), rect(rect_) {}

void Tile::drawRect() const {
    if (hasRect) {
        DrawRectangleLinesEx(rect, 1.0f, RED);
    }
}
