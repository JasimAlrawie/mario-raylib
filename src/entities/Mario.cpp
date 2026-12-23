#include "entities/Mario.hpp"
#include "classes/Dashboard.hpp"
#include "classes/Level.hpp"
#include "classes/Pause.hpp"
#include "classes/Sound.hpp"
#include <algorithm>
#include <cmath>

Mario::Mario(float x, float y, Level* level_, Dashboard* dashboard_, SoundManager* sound_,
             RenderTexture2D* screenTarget_, float gravity_)
    : EntityBase(x, y, gravity_),
      camera(Vec2D(x, y), this),
      sound(sound_),
      input(this),
      levelObj(level_),
      collision(this, level_),
      entityCollider(this),
      dashboard(dashboard_),
      screenTarget(screenTarget_) {
    if (levelObj) {
        auto& sp = levelObj->sprites;
        auto r1 = sp.get("mario_run1");
        auto r2 = sp.get("mario_run2");
        auto r3 = sp.get("mario_run3");
        auto idle = sp.get("mario_idle");
        auto jump = sp.get("mario_jump");
        if (r1 && r2 && r3 && idle && jump) {
            smallAnimation = Animation({r1->image, r2->image, r3->image}, idle->image, jump->image);
        }

        auto br1 = sp.get("mario_big_run1");
        auto br2 = sp.get("mario_big_run2");
        auto br3 = sp.get("mario_big_run3");
        auto bidle = sp.get("mario_big_idle");
        auto bjump = sp.get("mario_big_jump");
        if (br1 && br2 && br3 && bidle && bjump) {
            bigAnimation = Animation({br1->image, br2->image, br3->image}, bidle->image, bjump->image);
        }
    }

    jumpTrait = JumpTrait(this);
    goTrait = GoTrait(smallAnimation, &camera, this);
    bounceTrait = BounceTrait(this);

    pauseObj = std::make_unique<Pause>(this, dashboard, screenTarget);
}

Mario::~Mario() = default;

void Mario::update() {
    if (invincibilityFrames > 0) {
        invincibilityFrames -= 1;
    }

    input.checkForInput();
    updateTraits();
    applyGravity();
    // Clamp terminal velocity to prevent tunneling through 32px tiles
    if (vel.y > 15.0f) vel.y = 15.0f;

    moveMario();
    camera.move();
    checkEntityCollision();

    // Draw AFTER movement, collision resolution, and camera update (zero 1-frame jitter!)
    goTrait.drawEntity();
}

void Mario::updateTraits() {
    goTrait.update();
    bounceTrait.update();
}

void Mario::resetJumpAndBounce() {
    jumpTrait.reset();
    bounceTrait.reset();
}

void Mario::onHeadHitTile(int row, int col) {
    // End jump ascent immediately when hitting a ceiling/block
    inJump = false;
    obeyGravity = true;

    if (!levelObj) return;

    // 1. Check for interactive Block entity (CoinBox, CoinBrick, RandomBox) at (col, row)
    float targetX = static_cast<float>(col * 32);
    float targetY = static_cast<float>(row * 32);
    for (auto& ent : levelObj->entityList) {
        if (!ent || ent->type != "Block") continue;
        if (std::fabs(ent->rect.x - targetX) < 16.0f && std::fabs(ent->rect.y - targetY) < 16.0f) {
            onCollisionWithBlock(ent.get());
            return;
        }
    }

    // 2. Check for breakable brick tile
    if (row >= 0 && row < static_cast<int>(levelObj->level.size()) &&
        col >= 0 && col < static_cast<int>(levelObj->level[row].size())) {
        const Tile& tile = levelObj->level[row][col];
        if (tile.isBrick) {
            if (powerUpState >= 1) {
                levelObj->breakBrick(row, col);
            } else {
                if (sound) sound->playSFX(sound->bump);
            }
            return;
        }
    }

    if (sound) sound->playSFX(sound->bump);
}

void Mario::onFallOutOfBounds() {
    gameOver();
}

void Mario::moveMario() {
    rect.y += vel.y;
    collision.checkY();
    rect.x += vel.x;
    collision.checkX();
}

void Mario::checkEntityCollision() {
    if (!levelObj) return;
    auto listCopy = levelObj->entityList;
    for (auto& ent : listCopy) {
        if (!ent || ent->alive == AliveState::Removed) continue;
        if (ent->type == "Block") continue; // Blocks are triggered strictly by head-hit in onHeadHitTile()
        CollisionState state = entityCollider.check(ent.get());
        if (state.isColliding) {
            if (ent->type == "Item") {
                onCollisionWithItem(ent);
            } else if (ent->type == "Mob") {
                onCollisionWithMob(ent.get(), state);
            }
        }
    }
}

void Mario::onCollisionWithItem(const std::shared_ptr<EntityBase>& item) {
    if (!levelObj) return;
    auto& el = levelObj->entityList;
    el.erase(std::remove(el.begin(), el.end(), item), el.end());
    if (dashboard) {
        dashboard->points += 100;
        dashboard->coins += 1;
    }
    if (sound) sound->playSFX(sound->coin);
}

void Mario::onCollisionWithBlock(EntityBase* block) {
    if (!block) return;
    if (!block->triggered) {
        if (dashboard) dashboard->coins += 1;
        if (sound) sound->playSFX(sound->bump);
    } else {
        if (sound) sound->playSFX(sound->bump);
    }
    block->triggered = true;
}

void Mario::onCollisionWithMob(EntityBase* mob, const CollisionState& state) {
    if (!mob) return;
    if (mob->isRedMushroom() && mob->alive == AliveState::Alive) {
        powerup(1);
        killEntity(mob);
        if (sound) sound->playSFX(sound->powerup);
    } else if (state.isTop && (mob->alive == AliveState::Alive || mob->bouncing)) {
        if (sound) sound->playSFX(sound->stomp);
        rect.y = mob->rect.y - rect.height;
        bounce();
        killEntity(mob);
    } else if (state.isTop && mob->alive == AliveState::Alive && !mob->active) {
        if (sound) sound->playSFX(sound->stomp);
        rect.y = mob->rect.y - rect.height;
        mob->timer = 0.0f;
        bounce();
        mob->alive = AliveState::Dead;
    } else if (state.isColliding && mob->alive == AliveState::Alive && !mob->active && !mob->bouncing) {
        mob->bouncing = true;
        if (mob->rect.x < rect.x) {
            mob->setWalkDirection(-1);
            mob->rect.x -= 5.0f;
            if (sound) sound->playSFX(sound->kick);
        } else {
            mob->rect.x += 5.0f;
            mob->setWalkDirection(1);
            if (sound) sound->playSFX(sound->kick);
        }
    } else if (state.isColliding && mob->alive == AliveState::Alive && invincibilityFrames == 0) {
        if (powerUpState == 0) {
            gameOver();
        } else if (powerUpState == 1) {
            powerUpState = 0;
            goTrait.updateAnimation(smallAnimation);
            rect = {rect.x, rect.y + 32.0f, 32.0f, 32.0f};
            invincibilityFrames = 60;
            if (sound) sound->playSFX(sound->pipe);
        }
    }
}

void Mario::bounce() {
    bounceTrait.jump = true;
}

void Mario::killEntity(EntityBase* ent) {
    if (!ent) return;
    if (!ent->isKoopa()) {
        ent->alive = AliveState::Dead;
    } else {
        ent->timer = 0.0f;
        ent->setWalkSpeed(1.0f);
        ent->alive = AliveState::Alive;
        ent->active = false;
        ent->bouncing = false;
    }
    if (dashboard) dashboard->points += 100;
}

void Mario::gameOver() {
    if (restart) return;
    if (sound) sound->playDeath();

    int cx = static_cast<int>(camera.x + rect.x) + 16;
    int cy = static_cast<int>(rect.y) + 16;

    RenderTexture2D mask = LoadRenderTexture(640, 480);
    for (int radius = 500; radius > 20 && !WindowShouldClose(); radius -= 4) {
        if (sound) sound->updateMusic();

        BeginTextureMode(mask);
        ClearBackground({0, 0, 0, 128});
        BeginBlendMode(BLEND_ALPHA);
        DrawCircle(cx, 480 - cy, static_cast<float>(radius), {0, 0, 0, 0});
        EndBlendMode();
        EndTextureMode();

        BeginDrawing();
        if (screenTarget) {
            Rectangle src = {0, 0, static_cast<float>(screenTarget->texture.width),
                             -static_cast<float>(screenTarget->texture.height)};
            DrawTextureRec(screenTarget->texture, src, {0, 0}, WHITE);
        }
        Rectangle msrc = {0, 0, 640.0f, -480.0f};
        DrawTextureRec(mask.texture, msrc, {0, 0}, WHITE);
        EndDrawing();
    }
    UnloadRenderTexture(mask);

    while (sound && sound->isDeathPlaying() && !WindowShouldClose()) {
        sound->updateMusic();
        BeginDrawing();
        ClearBackground(BLACK);
        EndDrawing();
    }

    restart = true;
}

Vec2D Mario::getPos() const {
    return Vec2D(camera.x + rect.x, rect.y);
}

void Mario::setPos(float x, float y) {
    rect.x = x;
    rect.y = y;
}

void Mario::powerup(int powerupID) {
    if (powerUpState == 0 && powerupID == 1) {
        powerUpState = 1;
        goTrait.updateAnimation(bigAnimation);
        rect = {rect.x, rect.y - 32.0f, 32.0f, 64.0f};
        invincibilityFrames = 20;
    }
}
