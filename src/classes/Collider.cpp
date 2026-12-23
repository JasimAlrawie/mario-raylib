#include "classes/Collider.hpp"
#include "classes/Level.hpp"
#include "entities/EntityBase.hpp"

Collider::Collider(EntityBase* entity_, Level* level_)
    : entity(entity_), levelObj(level_) {}

void Collider::checkX() {
    if (!entity || !levelObj) return;
    if (leftLevelBorderReached() || rightLevelBorderReached()) {
        return;
    }

    int py = static_cast<int>(entity->getPosIndex().y);
    int px = static_cast<int>(entity->getPosIndex().x);

    if (py < 0 || py + 2 >= static_cast<int>(levelObj->level.size())) {
        return;
    }

    for (int r = py; r <= py + 2; ++r) {
        auto& row = levelObj->level[r];
        if (px < 0 || px >= static_cast<int>(row.size())) continue;
        for (int c = px; c < px + 2 && c < static_cast<int>(row.size()); ++c) {
            const Tile& tile = row[c];
            if (tile.hasRect && CheckCollisionRecs(entity->rect, tile.rect)) {
                if (entity->vel.x > 0.0f) {
                    entity->rect.x = tile.rect.x - entity->rect.width;
                    entity->vel.x = 0.0f;
                }
                if (entity->vel.x < 0.0f) {
                    entity->rect.x = tile.rect.x + tile.rect.width;
                    entity->vel.x = 0.0f;
                }
            }
        }
    }
}

void Collider::checkY() {
    if (!entity || !levelObj) return;
    entity->onGround = false;

    int py = static_cast<int>(entity->getPosIndex().y);
    int px = static_cast<int>(entity->getPosIndex().x);

    if (py < 0 || py + 2 >= static_cast<int>(levelObj->level.size())) {
        entity->onFallOutOfBounds();
        return;
    }

    for (int r = py; r <= py + 2; ++r) {
        auto& row = levelObj->level[r];
        if (px < 0 || px >= static_cast<int>(row.size())) continue;
        for (int c = px; c < px + 2 && c < static_cast<int>(row.size()); ++c) {
            const Tile& tile = row[c];
            if (tile.hasRect && CheckCollisionRecs(entity->rect, tile.rect)) {
                if (entity->vel.y > 0.0f) {
                    entity->onGround = true;
                    entity->rect.y = tile.rect.y - entity->rect.height;
                    entity->vel.y = 0.0f;
                    entity->resetJumpAndBounce();
                }
                if (entity->vel.y < 0.0f) {
                    entity->rect.y = tile.rect.y + tile.rect.height;
                    entity->vel.y = 0.0f;
                }
            }
        }
    }
}

bool Collider::rightLevelBorderReached() {
    if (entity->getPosIndexAsFloat().x > static_cast<float>(levelObj->levelLength - 1)) {
        entity->rect.x = static_cast<float>((levelObj->levelLength - 1) * 32);
        entity->vel.x = 0.0f;
        return true;
    }
    return false;
}

bool Collider::leftLevelBorderReached() {
    if (entity->rect.x < 0.0f) {
        entity->rect.x = 0.0f;
        entity->vel.x = 0.0f;
        return true;
    }
    return false;
}
