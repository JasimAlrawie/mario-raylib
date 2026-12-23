#pragma once

#include <memory>
#include "classes/Animation.hpp"
#include "classes/Camera.hpp"
#include "classes/Collider.hpp"
#include "classes/EntityCollider.hpp"
#include "classes/Input.hpp"
#include "entities/EntityBase.hpp"
#include "traits/BounceTrait.hpp"
#include "traits/GoTrait.hpp"
#include "traits/JumpTrait.hpp"

class Level;
class Dashboard;
class SoundManager;
class Pause;

class Mario : public EntityBase {
public:
    Camera2DGame camera;
    SoundManager* sound = nullptr;
    Input input;
    bool inAir = false;
    bool inJump = false;
    int powerUpState = 0;
    int invincibilityFrames = 0;

    Animation smallAnimation;
    Animation bigAnimation;

    JumpTrait jumpTrait;
    GoTrait goTrait;
    BounceTrait bounceTrait;

    Level* levelObj = nullptr;
    Collider collision;
    EntityCollider entityCollider;
    Dashboard* dashboard = nullptr;
    RenderTexture2D* screenTarget = nullptr;

    bool restart = false;
    bool pause = false;
    std::unique_ptr<Pause> pauseObj;

    // AK-47 mod
    bool hasAK47 = true;
    int akAmmo = 30;
    int akMaxAmmo = 30;
    int akFireCooldown = 0;
    int akReloadTimer = 0;
    int akMuzzleFlash = 0;

    Mario(float x, float y, Level* level_, Dashboard* dashboard_, SoundManager* sound_,
          RenderTexture2D* screenTarget_, float gravity_ = 0.8f);
    ~Mario() override;

    void update();
    void updateTraits() override;
    void resetJumpAndBounce() override;
    void onHeadHitTile(int row, int col) override;
    void onFallOutOfBounds() override;

    void moveMario();
    void checkEntityCollision();
    void bounce();
    void killEntity(EntityBase* ent);
    void gameOver();
    Vec2D getPos() const;
    void setPos(float x, float y);
    void powerup(int powerupID);
    void fireAK47();
    void reloadAK47();
    void toggleAK47();
    void updateAK47();
    void drawAK47() const;

private:
    void onCollisionWithItem(const std::shared_ptr<EntityBase>& item);
    void onCollisionWithBlock(EntityBase* block);
    void onCollisionWithMob(EntityBase* mob, const CollisionState& state);
};
