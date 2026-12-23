#include "classes/Collider.hpp"
#include "classes/Level.hpp"
#include "entities/EntityBase.hpp"
#include <algorithm>
#include <cmath>

Collider::Collider(EntityBase* entity_, Level* level_)
    : entity(entity_), levelObj(level_) {}

void Collider::checkX() {
    if (!entity || !levelObj || levelObj->level.empty()) return;
    if (leftLevelBorderReached() || rightLevelBorderReached()) {
        return;
    }

    int rows = static_cast<int>(levelObj->level.size());
    int cols = static_cast<int>(levelObj->level[0].size());

    // Exact AABB tile range overlapping the entity (small inset avoids snagging floors/ceilings)
    constexpr float eps = 0.01f;
    int minRow = std::max(0, static_cast<int>(std::floor((entity->rect.y + eps) / 32.0f)));
    int maxRow = std::min(rows - 1, static_cast<int>(std::floor((entity->rect.y + entity->rect.height - eps) / 32.0f)));
    int minCol = std::max(0, static_cast<int>(std::floor(entity->rect.x / 32.0f)));
    int maxCol = std::min(cols - 1, static_cast<int>(std::floor((entity->rect.x + entity->rect.width - eps) / 32.0f)));

    for (int r = minRow; r <= maxRow; ++r) {
        auto& row = levelObj->level[r];
        for (int c = minCol; c <= maxCol; ++c) {
            const Tile& tile = row[c];
            if (tile.hasRect && CheckCollisionRecs(entity->rect, tile.rect)) {
                if (entity->vel.x > 0.0f) {
                    entity->rect.x = tile.rect.x - entity->rect.width;
                    entity->vel.x = 0.0f;
                    return;
                } else if (entity->vel.x < 0.0f) {
                    entity->rect.x = tile.rect.x + tile.rect.width;
                    entity->vel.x = 0.0f;
                    return;
                }
            }
        }
    }
}

void Collider::checkY() {
    if (!entity || !levelObj || levelObj->level.empty()) return;
    entity->onGround = false;

    int rows = static_cast<int>(levelObj->level.size());
    int cols = static_cast<int>(levelObj->level[0].size());

    // Only die when actually falling below the bottom of the level (NOT above row 0!)
    if (entity->rect.y > static_cast<float>(rows * 32)) {
        entity->onFallOutOfBounds();
        return;
    }

    constexpr float eps = 0.01f;
    int minRow = std::max(0, static_cast<int>(std::floor(entity->rect.y / 32.0f)));
    int maxRow = std::min(rows - 1, static_cast<int>(std::floor((entity->rect.y + entity->rect.height - eps) / 32.0f)));
    int minCol = std::max(0, static_cast<int>(std::floor((entity->rect.x + eps) / 32.0f)));
    int maxCol = std::min(cols - 1, static_cast<int>(std::floor((entity->rect.x + entity->rect.width - eps) / 32.0f)));

    bool headHitHandled = false;
    for (int r = minRow; r <= maxRow; ++r) {
        auto& row = levelObj->level[r];
        for (int c = minCol; c <= maxCol; ++c) {
            const Tile& tile = row[c];
            if (tile.hasRect && CheckCollisionRecs(entity->rect, tile.rect)) {
                if (entity->vel.y > 0.0f) {
                    entity->onGround = true;
                    entity->rect.y = tile.rect.y - entity->rect.height;
                    entity->vel.y = 0.0f;
                    entity->resetJumpAndBounce();
                    return;
                } else if (entity->vel.y < 0.0f) {
                    entity->rect.y = tile.rect.y + tile.rect.height;
                    entity->vel.y = 0.0f;
                    if (!headHitHandled) {
                        headHitHandled = true;
                        // Prefer the tile closest to the entity's horizontal center
                        int centerCol = std::clamp(
                            static_cast<int>(std::floor((entity->rect.x + entity->rect.width * 0.5f) / 32.0f)),
                            minCol, maxCol
                        );
                        int hitCol = row[centerCol].hasRect ? centerCol : c;
                        entity->onHeadHitTile(r, hitCol);
                    }
                    return;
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
