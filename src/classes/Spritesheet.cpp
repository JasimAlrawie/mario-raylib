#include "classes/Spritesheet.hpp"
#include <iostream>

Spritesheet::Spritesheet(const std::string& filename) {
    std::string normalized = filename;
    if (normalized.rfind("./", 0) == 0) {
        normalized = normalized.substr(2);
    }

    const char* candidates[2] = {filename.c_str(), normalized.c_str()};
    for (const char* path : candidates) {
        if (FileExists(path)) {
            sheet = LoadImage(path);
            if (sheet.data != nullptr) {
                ImageFormat(&sheet, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
                loaded = true;
                return;
            }
        }
    }

    std::cerr << "[Warning] Unable to load spritesheet image: " << filename
              << " (cwd=" << GetWorkingDirectory()
              << ", appDir=" << GetApplicationDirectory()
              << ") - using placeholder graphics" << std::endl;
}

Spritesheet::~Spritesheet() {
    if (loaded && sheet.data != nullptr) {
        UnloadImage(sheet);
        loaded = false;
    }
}

Texture2D Spritesheet::makeSolidTexture(int width, int height, Color color) {
    Image img = GenImageColor(width, height, color);
    Texture2D tex = LoadTextureFromImage(img);
    SetTextureFilter(tex, TEXTURE_FILTER_POINT);
    UnloadImage(img);
    return tex;
}

Texture2D Spritesheet::imageAt(int x,
                               int y,
                               int scalingFactor,
                               bool useColorkey,
                               bool autoColorkey,
                               Color colorkey,
                               bool ignoreTileSize,
                               int xTileSize,
                               int yTileSize,
                               Color fallbackColor) const {
    int outW = xTileSize * scalingFactor;
    int outH = yTileSize * scalingFactor;

    if (!loaded || sheet.data == nullptr) {
        return makeSolidTexture(outW > 0 ? outW : 32, outH > 0 ? outH : 32, fallbackColor);
    }

    Rectangle src{};
    if (ignoreTileSize) {
        src = {static_cast<float>(x), static_cast<float>(y),
               static_cast<float>(xTileSize), static_cast<float>(yTileSize)};
    } else {
        src = {static_cast<float>(x * xTileSize), static_cast<float>(y * yTileSize),
               static_cast<float>(xTileSize), static_cast<float>(yTileSize)};
    }

    Image sub = ImageFromImage(sheet, src);
    ImageFormat(&sub, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    if (useColorkey) {
        Color key = colorkey;
        if (autoColorkey && sub.width > 0 && sub.height > 0) {
            key = GetImageColor(sub, 0, 0);
        }
        Color* pixels = static_cast<Color*>(sub.data);
        int count = sub.width * sub.height;
        for (int i = 0; i < count; ++i) {
            if (pixels[i].r == key.r && pixels[i].g == key.g && pixels[i].b == key.b) {
                pixels[i].a = 0;
            }
        }
    }

    if (scalingFactor != 1 && outW > 0 && outH > 0) {
        ImageResizeNN(&sub, outW, outH);
    }

    Texture2D tex = LoadTextureFromImage(sub);
    SetTextureFilter(tex, TEXTURE_FILTER_POINT);
    UnloadImage(sub);
    return tex;
}
