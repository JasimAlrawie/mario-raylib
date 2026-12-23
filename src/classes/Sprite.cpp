#include "classes/Sprite.hpp"

Sprite::Sprite(Texture2D image_,
               bool colliding_,
               std::shared_ptr<Animation> animation_,
               bool redrawBackground_)
    : image(image_),
      colliding(colliding_),
      animation(std::move(animation_)),
      redrawBackground(redrawBackground_) {}

void Sprite::drawSprite(float x, float y) {
    float px = x * 32.0f;
    float py = y * 32.0f;
    if (animation == nullptr) {
        if (image.id != 0) {
            DrawTexture(image, static_cast<int>(px), static_cast<int>(py), WHITE);
        }
    } else {
        animation->update();
        if (animation->image.id != 0) {
            DrawTexture(animation->image, static_cast<int>(px), static_cast<int>(py), WHITE);
        }
    }
}
