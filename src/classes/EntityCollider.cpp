#include "classes/EntityCollider.hpp"
#include "entities/EntityBase.hpp"

EntityCollider::EntityCollider(EntityBase* entity_) : entity(entity_) {}

CollisionState EntityCollider::check(const EntityBase* target) const {
    if (!entity || !target) return CollisionState(false, false);
    if (CheckCollisionRecs(entity->rect, target->rect)) {
        return determineSide(target->rect, entity->rect);
    }
    return CollisionState(false, false);
}

CollisionState EntityCollider::determineSide(const Rectangle& rect1, const Rectangle& rect2) const {
    Vector2 bl = {rect2.x, rect2.y + rect2.height};
    Vector2 br = {rect2.x + rect2.width, rect2.y + rect2.height};
    Vector2 mb = {rect2.x + rect2.width * 0.5f, rect2.y + rect2.height};

    if (CheckCollisionPointRec(bl, rect1) ||
        CheckCollisionPointRec(br, rect1) ||
        CheckCollisionPointRec(mb, rect1)) {
        Vector2 mlHalf = {rect1.x * 0.5f, (rect1.y + rect1.height * 0.5f) * 0.5f};
        Vector2 mrHalf = {(rect1.x + rect1.width) * 0.5f, (rect1.y + rect1.height * 0.5f) * 0.5f};
        if (CheckCollisionPointRec(mlHalf, rect2) ||
            CheckCollisionPointRec(mrHalf, rect2)) {
            return CollisionState(true, false);
        } else {
            if (entity->vel.y > 0.0f) {
                return CollisionState(true, true);
            }
        }
    }
    return CollisionState(true, false);
}
