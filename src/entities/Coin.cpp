#include "entities/Coin.hpp"
#include "classes/Camera.hpp"
#include "classes/Sprites.hpp"

Coin::Coin(Sprites* sprites_, float x, float y, float gravity_)
    : EntityBase(x, y, gravity_), sprites(sprites_) {
    if (sprites) {
        auto sp = sprites->get("coin");
        if (sp && sp->animation) {
            animation = *sp->animation;
        }
    }
    type = "Item";
}

void Coin::update(Camera2DGame& cam) {
    if (alive == AliveState::Alive) {
        animation.update();
        if (animation.image.id != 0) {
            DrawTexture(animation.image,
                        static_cast<int>(rect.x + cam.x),
                        static_cast<int>(rect.y),
                        WHITE);
        }
    }
}
