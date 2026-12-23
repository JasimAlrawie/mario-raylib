#include "classes/Camera.hpp"
#include "classes/Level.hpp"
#include "entities/EntityBase.hpp"
#include "entities/Mario.hpp"

Camera2DGame::Camera2DGame(Vec2D pos_, EntityBase* entity_)
    : pos(pos_), entity(entity_), x(pos_.x * 32.0f), y(pos_.y * 32.0f) {}

void Camera2DGame::move() {
    if (!entity) return;
    float xPosFloat = entity->getPosIndexAsFloat().x;
    float maxCamX = 50.0f;
    if (auto* mario = dynamic_cast<Mario*>(entity)) {
        if (mario->levelObj && mario->levelObj->levelLength > 20) {
            maxCamX = static_cast<float>(mario->levelObj->levelLength - 10);
        }
    }
    if (10.0f < xPosFloat && xPosFloat < maxCamX) {
        pos.x = -xPosFloat + 10.0f;
    }
    x = pos.x * 32.0f;
    y = pos.y * 32.0f;
}
