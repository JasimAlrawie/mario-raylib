#include "classes/Font.hpp"
#include "classes/Spritesheet.hpp"

FontRenderer::FontRenderer(const std::string& filePath, int /*size*/) {
    chars = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
    Spritesheet sheet(filePath);
    if (!sheet.loaded) {
        usingBitmapFont = false;
        return;
    }
    usingBitmapFont = true;
    int row = 0;
    int charAt = 0;
    for (char c : chars) {
        if (charAt == 16) {
            charAt = 0;
            row += 1;
        }
        charSprites[c] = sheet.imageAt(
            charAt, row, 2,
            true, false, {0, 0, 0, 255},
            false, 8, 8
        );
        charAt += 1;
    }
}

FontRenderer::~FontRenderer() {
    for (auto& kv : charSprites) {
        if (kv.second.id != 0) {
            UnloadTexture(kv.second);
        }
    }
    charSprites.clear();
}

void FontRenderer::drawChar(char c, float x, float y, int size) const {
    if (usingBitmapFont) {
        auto it = charSprites.find(c);
        if (it != charSprites.end() && it->second.id != 0) {
            Rectangle src = {0, 0, static_cast<float>(it->second.width), static_cast<float>(it->second.height)};
            Rectangle dst = {x, y, static_cast<float>(size), static_cast<float>(size)};
            DrawTexturePro(it->second, src, dst, {0, 0}, 0.0f, WHITE);
            return;
        }
    }
    char buf[2] = {c, '\0'};
    DrawText(buf, static_cast<int>(x), static_cast<int>(y), size, WHITE);
}
