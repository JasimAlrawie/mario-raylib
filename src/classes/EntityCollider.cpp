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
    // rect1 = target (mob), rect2 = self (Mario)
    // True stomp: self is descending and self's bottom edge is in the upper part of target
    if (entity->vel.y > 0.0f) {
        float selfBottom = rect2.y + rect2.height;
        float penetrationFromTop = selfBottom - rect1.y;
        if (penetrationFromTop >= 0.0f && penetrationFromTop <= rect1.height * 0.65f) {
            return CollisionState(true, true);
        }
    }
    return CollisionState(true, false);
}
