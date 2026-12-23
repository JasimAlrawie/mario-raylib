#pragma once

#include <memory>
#include <string>
#include <vector>
#include "classes/Sprites.hpp"
#include "classes/Tile.hpp"
#include "entities/EntityBase.hpp"

class Dashboard;
class SoundManager;
class Camera2DGame;

struct BrickDebris {
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
};

struct AKBullet {
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    int life = 70;
    bool alive = true;
};

struct ShellCasing {
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    int life = 45;
};

class Level {
public:
    Sprites sprites;
    Dashboard* dashboard = nullptr;
    SoundManager* sound = nullptr;
    std::vector<std::vector<Tile>> level;
    int levelLength = 0;
    std::vector<std::shared_ptr<EntityBase>> entityList;
    std::vector<BrickDebris> brickDebris;
    std::vector<AKBullet> bullets;
    std::vector<ShellCasing> casings;

    Level(SoundManager* sound_, Dashboard* dashboard_);

    void loadLevel(const std::string& levelName);
    void drawLevel(Camera2DGame& camera);
    void updateEntities(Camera2DGame& camera);
    void updateDebris(Camera2DGame& camera);
    void updateBullets(Camera2DGame& camera);
    void spawnBullet(float x, float y, int direction);
    bool breakBrick(int row, int col);

    void addCloudSprite(int x, int y);
    void addPipeSprite(int x, int y, int length = 2);
    void addBushSprite(int x, int y);
    void addCoinBox(int x, int y);
    void addRandomBox(int x, int y, const std::string& item);
    void addCoin(float x, float y);
    void addCoinBrick(int x, int y);
    void addGoomba(float x, float y);
    void addKoopa(float x, float y);
    void addRedMushroom(float x, float y);

private:
    void loadLayers(int skyXStart, int skyXEnd, int skyYStart, int skyYEnd, int groundYStart, int groundYEnd);
};
