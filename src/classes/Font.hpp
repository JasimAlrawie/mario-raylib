#pragma once

#include <raylib.h>
#include <string>
#include <unordered_map>

class FontRenderer {
public:
    std::string chars;
    std::unordered_map<char, Texture2D> charSprites;
    bool usingBitmapFont = false;

    FontRenderer(const std::string& filePath, int size);
    virtual ~FontRenderer();

    void drawChar(char c, float x, float y, int size) const;
};
