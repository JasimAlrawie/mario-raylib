#include "classes/Level.hpp"
#include "classes/Camera.hpp"
#include "classes/Dashboard.hpp"
#include "classes/Sound.hpp"
#include "entities/Coin.hpp"
#include "entities/CoinBox.hpp"
#include "entities/CoinBrick.hpp"
#include "entities/Goomba.hpp"
#include "entities/Koopa.hpp"
#include "entities/Mushroom.hpp"
#include "entities/RandomBox.hpp"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

Level::Level(SoundManager* sound_, Dashboard* dashboard_)
    : dashboard(dashboard_), sound(sound_) {}

void Level::loadLevel(const std::string& levelName) {
    entityList.clear();
    brickDebris.clear();
    bullets.clear();
    casings.clear();
    level.clear();

    std::string path = "./levels/" + levelName + ".json";
    if (!FileExists(path.c_str())) {
        path = "levels/" + levelName + ".json";
    }
    std::ifstream f(path);
    if (!f.is_open()) {
        std::cerr << "[Error] Could not open level JSON: " << path << std::endl;
        return;
    }

    json data;
    f >> data;

    levelLength = data.value("length", 60);

    const auto& layers = data["level"]["layers"];
    loadLayers(
        layers["sky"]["x"][0].get<int>(),
        layers["sky"]["x"][1].get<int>(),
        layers["sky"]["y"][0].get<int>(),
        layers["sky"]["y"][1].get<int>(),
        layers["ground"]["y"][0].get<int>(),
        layers["ground"]["y"][1].get<int>()
    );

    if (data["level"].contains("objects")) {
        const auto& objects = data["level"]["objects"];
        if (objects.contains("bush")) {
            for (const auto& b : objects["bush"]) {
                addBushSprite(b[0].get<int>(), b[1].get<int>());
            }
        }
        if (objects.contains("cloud")) {
            for (const auto& c : objects["cloud"]) {
                addCloudSprite(c[0].get<int>(), c[1].get<int>());
            }
        }
        if (objects.contains("pipe")) {
            for (const auto& p : objects["pipe"]) {
                addPipeSprite(p[0].get<int>(), p[1].get<int>(), p[2].get<int>());
            }
        }
        if (objects.contains("sky")) {
            for (const auto& s : objects["sky"]) {
                int x = s[0].get<int>();
                int y = s[1].get<int>();
                if (y >= 0 && y < static_cast<int>(level.size()) &&
                    x >= 0 && x < static_cast<int>(level[y].size())) {
                    level[y][x] = Tile(sprites.get("sky"), false);
                }
            }
        }
        if (objects.contains("bricks")) {
            for (const auto& b : objects["bricks"]) {
                int x = b[0].get<int>();
                int y = b[1].get<int>();
                if (y >= 0 && y < static_cast<int>(level.size()) &&
                    x >= 0 && x < static_cast<int>(level[y].size())) {
                    level[y][x] = Tile(
                        sprites.get("bricks"),
                        true,
                        {static_cast<float>(x * 32), static_cast<float>(y * 32), 32.0f, 32.0f},
                        true // breakable brick!
                    );
                }
            }
        }
        if (objects.contains("ground")) {
            for (const auto& g : objects["ground"]) {
                int x = g[0].get<int>();
                int y = g[1].get<int>();
                if (y >= 0 && y < static_cast<int>(level.size()) &&
                    x >= 0 && x < static_cast<int>(level[y].size())) {
                    level[y][x] = Tile(
                        sprites.get("ground"),
                        true,
                        {static_cast<float>(x * 32), static_cast<float>(y * 32), 32.0f, 32.0f}
                    );
                }
            }
        }
    }

    if (data["level"].contains("entities")) {
        const auto& ents = data["level"]["entities"];
        if (ents.contains("CoinBox")) {
            for (const auto& e : ents["CoinBox"]) {
                addCoinBox(e[0].get<int>(), e[1].get<int>());
            }
        }
        if (ents.contains("Goomba")) {
            for (const auto& e : ents["Goomba"]) {
                addGoomba(e[0].get<float>(), e[1].get<float>());
            }
        }
        if (ents.contains("Koopa")) {
            for (const auto& e : ents["Koopa"]) {
                addKoopa(e[0].get<float>(), e[1].get<float>());
            }
        }
        if (ents.contains("coin")) {
            for (const auto& e : ents["coin"]) {
                addCoin(e[0].get<float>(), e[1].get<float>());
            }
        }
        if (ents.contains("coinBrick")) {
            for (const auto& e : ents["coinBrick"]) {
                addCoinBrick(e[0].get<int>(), e[1].get<int>());
            }
        }
        if (ents.contains("RandomBox")) {
            for (const auto& e : ents["RandomBox"]) {
                addRandomBox(e[0].get<int>(), e[1].get<int>(), e[2].get<std::string>());
            }
        }
    }
}

void Level::loadLayers(int skyXStart, int skyXEnd, int skyYStart, int skyYEnd,
                       int groundYStart, int groundYEnd) {
    int height = (skyYEnd - skyYStart) + (groundYEnd - groundYStart);
    int width = skyXEnd - skyXStart;
    level.assign(height, std::vector<Tile>(width));

    auto skySp = sprites.get("sky");
    auto groundSp = sprites.get("ground");

    for (int col = 0; col < width; ++col) {
        int x = skyXStart + col;
        int row = 0;
        for (int y = skyYStart; y < skyYEnd; ++y, ++row) {
            level[row][col] = Tile(skySp, false);
        }
        for (int y = groundYStart; y < groundYEnd; ++y, ++row) {
            level[row][col] = Tile(
                groundSp,
                true,
                {static_cast<float>(x * 32), static_cast<float>((y - 1) * 32), 32.0f, 32.0f}
            );
        }
    }
}

bool Level::breakBrick(int row, int col) {
    if (row < 0 || row >= static_cast<int>(level.size())) return false;
    if (col < 0 || col >= static_cast<int>(level[row].size())) return false;
    Tile& tile = level[row][col];
    if (!tile.isBrick) return false;

    float bx = static_cast<float>(col * 32);
    float by = static_cast<float>(row * 32);

    // Spawn 4 flying brick debris chunks
    brickDebris.push_back({bx + 4.0f,  by + 4.0f,  -2.2f, -8.5f});
    brickDebris.push_back({bx + 20.0f, by + 4.0f,   2.2f, -8.5f});
    brickDebris.push_back({bx + 4.0f,  by + 20.0f, -1.6f, -5.5f});
    brickDebris.push_back({bx + 20.0f, by + 20.0f,  1.6f, -5.5f});

    tile = Tile(sprites.get("sky"), false, {}, false);
    if (dashboard) dashboard->points += 50;
    if (sound) sound->playSFX(sound->brick_bump);
    return true;
}

void Level::updateDebris(Camera2DGame& camera) {
    for (auto& d : brickDebris) {
        d.x += d.vx;
        d.y += d.vy;
        d.vy += 0.55f;
        DrawRectangle(static_cast<int>(d.x + camera.x), static_cast<int>(d.y), 10, 10, {156, 74, 0, 255});
        DrawRectangleLines(static_cast<int>(d.x + camera.x), static_cast<int>(d.y), 10, 10, BLACK);
    }
    brickDebris.erase(
        std::remove_if(brickDebris.begin(), brickDebris.end(),
                       [](const BrickDebris& d) { return d.y > 520.0f; }),
        brickDebris.end()
    );
}

void Level::updateEntities(Camera2DGame& cam) {
    for (size_t i = 0; i < entityList.size(); ++i) {
        if (entityList[i]) {
            entityList[i]->update(cam);
        }
    }
    entityList.erase(
        std::remove_if(entityList.begin(), entityList.end(),
                       [](const std::shared_ptr<EntityBase>& e) {
                           return !e || e->alive == AliveState::Removed;
                       }),
        entityList.end()
    );
}

void Level::drawLevel(Camera2DGame& camera) {
    auto skySp = sprites.get("sky");
    int xStart = 0 - static_cast<int>(camera.pos.x + 1);
    int xEnd = 20 - static_cast<int>(camera.pos.x - 1);

    for (int y = 0; y < 15 && y < static_cast<int>(level.size()); ++y) {
        for (int x = xStart; x < xEnd; ++x) {
            if (x < 0 || x >= static_cast<int>(level[y].size())) continue;
            const Tile& tile = level[y][x];
            if (tile.sprite != nullptr) {
                if (tile.sprite->redrawBackground && skySp && skySp->image.id != 0) {
                    DrawTexture(skySp->image,
                                static_cast<int>((x + camera.pos.x) * 32.0f),
                                y * 32,
                                WHITE);
                }
                tile.sprite->drawSprite(x + camera.pos.x, static_cast<float>(y));
            }
        }
    }
    updateEntities(camera);
    updateBullets(camera);
    updateDebris(camera);
}

void Level::addCloudSprite(int x, int y) {
    for (int yOff = 0; yOff < 2; ++yOff) {
        for (int xOff = 0; xOff < 3; ++xOff) {
            int ry = y + yOff;
            int rx = x + xOff;
            if (ry >= 0 && ry < static_cast<int>(level.size()) &&
                rx >= 0 && rx < static_cast<int>(level[ry].size())) {
                std::string name = "cloud" + std::to_string(yOff + 1) + "_" + std::to_string(xOff + 1);
                level[ry][rx] = Tile(sprites.get(name), false);
            }
        }
    }
}

void Level::addPipeSprite(int x, int y, int length) {
    if (y < 0 || y >= static_cast<int>(level.size())) return;
    if (x < 0 || x + 1 >= static_cast<int>(level[y].size())) return;

    level[y][x] = Tile(sprites.get("pipeL"), true, {static_cast<float>(x * 32), static_cast<float>(y * 32), 32.0f, 32.0f});
    level[y][x + 1] = Tile(sprites.get("pipeR"), true, {static_cast<float>((x + 1) * 32), static_cast<float>(y * 32), 32.0f, 32.0f});

    for (int i = 1; i < length + 20; ++i) {
        int ry = y + i;
        if (ry >= static_cast<int>(level.size())) break;
        level[ry][x] = Tile(sprites.get("pipe2L"), true, {static_cast<float>(x * 32), static_cast<float>(ry * 32), 32.0f, 32.0f});
        level[ry][x + 1] = Tile(sprites.get("pipe2R"), true, {static_cast<float>((x + 1) * 32), static_cast<float>(ry * 32), 32.0f, 32.0f});
    }
}

void Level::addBushSprite(int x, int y) {
    if (y < 0 || y >= static_cast<int>(level.size())) return;
    if (x < 0 || x + 2 >= static_cast<int>(level[y].size())) return;
    level[y][x] = Tile(sprites.get("bush_1"), false);
    level[y][x + 1] = Tile(sprites.get("bush_2"), false);
    level[y][x + 2] = Tile(sprites.get("bush_3"), false);
}

void Level::addCoinBox(int x, int y) {
    if (y >= 0 && y < static_cast<int>(level.size()) && x >= 0 && x < static_cast<int>(level[y].size())) {
        level[y][x] = Tile(nullptr, true, {static_cast<float>(x * 32), static_cast<float>(y * 32), 32.0f, 32.0f});
    }
    entityList.push_back(std::make_shared<CoinBox>(&sprites, static_cast<float>(x), static_cast<float>(y), sound, dashboard));
}

void Level::addRandomBox(int x, int y, const std::string& item) {
    if (y >= 0 && y < static_cast<int>(level.size()) && x >= 0 && x < static_cast<int>(level[y].size())) {
        level[y][x] = Tile(nullptr, true, {static_cast<float>(x * 32), static_cast<float>(y * 32), 32.0f, 32.0f});
    }
    entityList.push_back(std::make_shared<RandomBox>(&sprites, static_cast<float>(x), static_cast<float>(y), item, sound, dashboard, this));
}

void Level::addCoin(float x, float y) {
    entityList.push_back(std::make_shared<Coin>(&sprites, x, y));
}

void Level::addCoinBrick(int x, int y) {
    if (y >= 0 && y < static_cast<int>(level.size()) && x >= 0 && x < static_cast<int>(level[y].size())) {
        level[y][x] = Tile(nullptr, true, {static_cast<float>(x * 32), static_cast<float>(y * 32), 32.0f, 32.0f});
    }
    entityList.push_back(std::make_shared<CoinBrick>(&sprites, static_cast<float>(x), static_cast<float>(y), sound, dashboard));
}

void Level::addGoomba(float x, float y) {
    entityList.push_back(std::make_shared<Goomba>(&sprites, x, y, this, sound));
}

void Level::addKoopa(float x, float y) {
    entityList.push_back(std::make_shared<Koopa>(&sprites, x, y, this, sound));
}

void Level::addRedMushroom(float x, float y) {
    entityList.push_back(std::make_shared<RedMushroom>(&sprites, x, y, this, sound));
}

void Level::spawnBullet(float x, float y, int direction) {
    float dir = (direction >= 0) ? 1.0f : -1.0f;
    bullets.push_back({x, y, dir * 11.0f, 70, true});
    // Eject spinning brass shell casing backward and upward
    casings.push_back({x - dir * 12.0f, y - 2.0f, -dir * 2.2f, -4.2f, 45});
}

void Level::updateBullets(Camera2DGame& camera) {
    int rows = static_cast<int>(level.size());
    int cols = rows > 0 ? static_cast<int>(level[0].size()) : 0;

    for (auto& b : bullets) {
        if (!b.alive) continue;
        b.x += b.vx;
        b.life -= 1;
        if (b.life <= 0) {
            b.alive = false;
            continue;
        }

        // Tile collision (shatters brick tiles!)
        int col = static_cast<int>(std::floor(b.x / 32.0f));
        int row = static_cast<int>(std::floor(b.y / 32.0f));
        if (row < 0 || row >= rows || col < 0 || col >= cols) {
            b.alive = false;
            continue;
        }
        if (level[row][col].hasRect) {
            if (level[row][col].isBrick) {
                breakBrick(row, col);
            } else if (sound) {
                sound->playSFX(sound->bump);
            }
            b.alive = false;
            continue;
        }

        // Enemy collision
        Rectangle bRect = {b.x - 4.0f, b.y - 3.0f, 10.0f, 6.0f};
        for (auto& ent : entityList) {
            if (!ent || ent->alive != AliveState::Alive) continue;
            if (ent->type != "Mob" || ent->isRedMushroom()) continue;
            if (CheckCollisionRecs(bRect, ent->rect)) {
                ent->alive = AliveState::Dead;
                ent->bouncing = false;
                if (dashboard) dashboard->points += 100;
                if (sound) sound->playSFX(sound->kick);
                b.alive = false;
                break;
            }
        }

        if (b.alive) {
            int drawX = static_cast<int>(b.x + camera.x);
            int drawY = static_cast<int>(b.y);
            // Bright golden tracer + white hot tip
            DrawRectangle(drawX - 4, drawY - 2, 10, 4, {255, 200, 40, 255});
            DrawRectangle(b.vx > 0 ? drawX + 4 : drawX - 6, drawY - 1, 4, 2, WHITE);
        }
    }

    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(), [](const AKBullet& b) { return !b.alive; }),
        bullets.end()
    );

    // Update spinning brass shell casings
    for (auto& c : casings) {
        c.x += c.vx;
        c.y += c.vy;
        c.vy += 0.35f;
        c.life -= 1;
        int drawX = static_cast<int>(c.x + camera.x);
        int drawY = static_cast<int>(c.y);
        DrawRectangle(drawX, drawY, 4, 2, {235, 190, 50, 255});
    }
    casings.erase(
        std::remove_if(casings.begin(), casings.end(), [](const ShellCasing& c) { return c.life <= 0; }),
        casings.end()
    );
}
