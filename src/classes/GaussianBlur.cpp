#include "classes/GaussianBlur.hpp"
#include <algorithm>
#include <vector>

GaussianBlur::GaussianBlur(int kernelSize_) : kernelSize(kernelSize_) {}

Texture2D GaussianBlur::filter(const Image& src) const {
    Image img = ImageCopy(src);
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    ImageFlipVertical(&img); // RenderTexture2D images are flipped in OpenGL

    int w = img.width;
    int h = img.height;
    int radius = std::max(1, kernelSize);

    Color* pixels = static_cast<Color*>(img.data);
    std::vector<Color> tmp(w * h);

    // 2-pass separable box blur (fast approximation of scipy gaussian_filter)
    for (int pass = 0; pass < 2; ++pass) {
        // Horizontal pass
        for (int y = 0; y < h; ++y) {
            int rSum = 0, gSum = 0, bSum = 0, count = 0;
            for (int x = 0; x <= std::min(radius, w - 1); ++x) {
                const Color& c = pixels[y * w + x];
                rSum += c.r; gSum += c.g; bSum += c.b;
                ++count;
            }
            for (int x = 0; x < w; ++x) {
                tmp[y * w + x] = {
                    static_cast<unsigned char>(rSum / count),
                    static_cast<unsigned char>(gSum / count),
                    static_cast<unsigned char>(bSum / count),
                    255
                };
                int addX = x + radius + 1;
                if (addX < w) {
                    const Color& c = pixels[y * w + addX];
                    rSum += c.r; gSum += c.g; bSum += c.b;
                    ++count;
                }
                int remX = x - radius;
                if (remX >= 0) {
                    const Color& c = pixels[y * w + remX];
                    rSum -= c.r; gSum -= c.g; bSum -= c.b;
                    --count;
                }
            }
        }
        // Vertical pass
        for (int x = 0; x < w; ++x) {
            int rSum = 0, gSum = 0, bSum = 0, count = 0;
            for (int y = 0; y <= std::min(radius, h - 1); ++y) {
                const Color& c = tmp[y * w + x];
                rSum += c.r; gSum += c.g; bSum += c.b;
                ++count;
            }
            for (int y = 0; y < h; ++y) {
                pixels[y * w + x] = {
                    static_cast<unsigned char>(rSum / count),
                    static_cast<unsigned char>(gSum / count),
                    static_cast<unsigned char>(bSum / count),
                    255
                };
                int addY = y + radius + 1;
                if (addY < h) {
                    const Color& c = tmp[addY * w + x];
                    rSum += c.r; gSum += c.g; bSum += c.b;
                    ++count;
                }
                int remY = y - radius;
                if (remY >= 0) {
                    const Color& c = tmp[remY * w + x];
                    rSum -= c.r; gSum -= c.g; bSum -= c.b;
                    --count;
                }
            }
        }
    }

    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    return tex;
}
