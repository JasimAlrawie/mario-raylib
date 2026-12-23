#pragma once

#include <raylib.h>
#include <string>

class Spritesheet {
public:
    Image sheet{};
    bool loaded = false;

    explicit Spritesheet(const std::string& filename);
    ~Spritesheet();

    Spritesheet(const Spritesheet&) = delete;
    Spritesheet& operator=(const Spritesheet&) = delete;

    // useColorkey: whether colorkey is applied
    // autoColorkey: mirrors Pygame colorkey == -1 (sample pixel at (0,0))
    Texture2D imageAt(int x,
                      int y,
                      int scalingFactor,
                      bool useColorkey = false,
                      bool autoColorkey = false,
                      Color colorkey = {0, 0, 0, 255},
                      bool ignoreTileSize = false,
                      int xTileSize = 16,
                      int yTileSize = 16,
                      Color fallbackColor = MAGENTA) const;

    static Texture2D makeSolidTexture(int width, int height, Color color);
};
