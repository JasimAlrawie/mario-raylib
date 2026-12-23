#include "classes/Sprites.hpp"
#include "classes/Spritesheet.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

namespace {
void parseColorKey(const json& spriteJson, bool& useCK, bool& autoCK, Color& ck) {
    useCK = false;
    autoCK = false;
    ck = {0, 0, 0, 255};
    if (!spriteJson.contains("colorKey") || spriteJson["colorKey"].is_null()) {
        return;
    }
    if (spriteJson["colorKey"].is_number_integer() && spriteJson["colorKey"].get<int>() == -1) {
        useCK = true;
        autoCK = true;
    } else if (spriteJson["colorKey"].is_array() && spriteJson["colorKey"].size() >= 3) {
        useCK = true;
        ck = {
            static_cast<unsigned char>(spriteJson["colorKey"][0].get<int>()),
            static_cast<unsigned char>(spriteJson["colorKey"][1].get<int>()),
            static_cast<unsigned char>(spriteJson["colorKey"][2].get<int>()),
            255
        };
    }
}
} // namespace

Color Sprites::fallbackColorFor(const std::string& name) {
    if (name == "sky") return {92, 148, 252, 255};
    if (name == "ground") return {200, 76, 12, 255};
    if (name == "bricks") return {180, 60, 20, 255};
    if (name == "empty") return {140, 100, 60, 255};
    if (name.rfind("pipe", 0) == 0) return {0, 168, 0, 255};
    if (name.rfind("cloud", 0) == 0) return {248, 248, 248, 255};
    if (name.rfind("bush", 0) == 0) return {0, 180, 40, 255};
    if (name.rfind("CoinBox", 0) == 0) return {252, 188, 60, 255};
    if (name.rfind("coin", 0) == 0) return {252, 216, 40, 255};
    if (name.rfind("mario", 0) == 0) return {228, 32, 32, 255};
    if (name.rfind("goomba", 0) == 0) return {136, 72, 24, 255};
    if (name.rfind("koopa", 0) == 0) return {32, 160, 64, 255};
    if (name == "mushroom") return {220, 40, 40, 255};
    return MAGENTA;
}

Sprites::Sprites() {
    loadSprites({
        "./sprites/Mario.json",
        "./sprites/Goomba.json",
        "./sprites/Koopa.json",
        "./sprites/Animations.json",
        "./sprites/BackgroundSprites.json",
        "./sprites/ItemAnimations.json",
        "./sprites/RedMushroom.json"
    });
}

Sprites::~Sprites() {
    for (auto& tex : ownedTextures) {
        if (tex.id != 0) {
            UnloadTexture(tex);
        }
    }
    ownedTextures.clear();
}

std::shared_ptr<Sprite> Sprites::get(const std::string& name) const {
    auto it = spriteCollection.find(name);
    if (it != spriteCollection.end()) {
        return it->second;
    }
    return nullptr;
}

void Sprites::loadSprites(const std::vector<std::string>& urlList) {
    for (const auto& url : urlList) {
        std::ifstream f(url);
        if (!f.is_open()) {
            std::cerr << "[Warning] Could not open sprite JSON: " << url << std::endl;
            continue;
        }
        json data;
        f >> data;

        std::string sheetURL = data.value("spriteSheetURL", "");
        Spritesheet sheet(sheetURL);
        std::string type = data.value("type", "");

        if (type == "background") {
            for (const auto& sp : data["sprites"]) {
                bool useCK = false, autoCK = false;
                Color ck{};
                parseColorKey(sp, useCK, autoCK, ck);
                std::string name = sp["name"].get<std::string>();
                Texture2D tex = sheet.imageAt(
                    sp["x"].get<int>(),
                    sp["y"].get<int>(),
                    sp["scalefactor"].get<int>(),
                    useCK, autoCK, ck,
                    false, 16, 16,
                    fallbackColorFor(name)
                );
                ownedTextures.push_back(tex);
                spriteCollection[name] = std::make_shared<Sprite>(
                    tex,
                    sp.value("collision", false),
                    nullptr,
                    sp.value("redrawBg", false)
                );
            }
        } else if (type == "animation") {
            for (const auto& sp : data["sprites"]) {
                bool useCK = false, autoCK = false;
                Color ck{};
                parseColorKey(sp, useCK, autoCK, ck);
                std::string name = sp["name"].get<std::string>();
                std::vector<Texture2D> images;
                for (const auto& img : sp["images"]) {
                    Texture2D tex = sheet.imageAt(
                        img["x"].get<int>(),
                        img["y"].get<int>(),
                        img["scale"].get<int>(),
                        useCK, autoCK, ck,
                        false, 16, 16,
                        fallbackColorFor(name)
                    );
                    ownedTextures.push_back(tex);
                    images.push_back(tex);
                }
                auto anim = std::make_shared<Animation>(
                    std::move(images), Texture2D{}, Texture2D{}, sp.value("deltaTime", 10)
                );
                spriteCollection[name] = std::make_shared<Sprite>(Texture2D{}, false, anim, false);
            }
        } else if (type == "character" || type == "item") {
            int defaultXSize = 16;
            int defaultYSize = 16;
            if (data.contains("size") && data["size"].is_array() && data["size"].size() >= 2) {
                defaultXSize = data["size"][0].get<int>();
                defaultYSize = data["size"][1].get<int>();
            }
            for (const auto& sp : data["sprites"]) {
                bool useCK = false, autoCK = false;
                Color ck{};
                parseColorKey(sp, useCK, autoCK, ck);
                int xSize = sp.value("xsize", defaultXSize);
                int ySize = sp.value("ysize", defaultYSize);
                std::string name = sp["name"].get<std::string>();
                Texture2D tex = sheet.imageAt(
                    sp["x"].get<int>(),
                    sp["y"].get<int>(),
                    sp["scalefactor"].get<int>(),
                    useCK, autoCK, ck,
                    true, xSize, ySize,
                    fallbackColorFor(name)
                );
                ownedTextures.push_back(tex);
                spriteCollection[name] = std::make_shared<Sprite>(
                    tex,
                    sp.value("collision", false),
                    nullptr,
                    false
                );
            }
        }
    }
}
