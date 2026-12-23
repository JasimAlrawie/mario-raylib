#include "classes/Camera.hpp"
#include "entities/EntityBase.hpp"

Camera2DGame::Camera2DGame(Vec2D pos_, EntityBase* entity_)
    : pos(pos_), entity(entity_), x(pos_.x * 32.0f), y(pos_.y * 32.0f) {}

void Camera2DGame::move() {
    if (!entity) return;
    float xPosFloat = entity->getPosIndexAsFloat().x;
    if (10.0f < xPosFloat && xPosFloat < 50.0f) {
        pos.x = -xPosFloat + 10.0f;
    }
    x = pos.x * 32.0f;
    y = pos.y * 32.0f;
}
