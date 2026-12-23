#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "classes/Sprite.hpp"

class Sprites {
public:
    std::unordered_map<std::string, std::shared_ptr<Sprite>> spriteCollection;

    Sprites();
    ~Sprites();

    std::shared_ptr<Sprite> get(const std::string& name) const;

private:
    std::vector<Texture2D> ownedTextures;
    void loadSprites(const std::vector<std::string>& urlList);
    static Color fallbackColorFor(const std::string& name);
};
