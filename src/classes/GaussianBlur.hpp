#pragma once

#include <raylib.h>

class GaussianBlur {
public:
    int kernelSize = 7;

    explicit GaussianBlur(int kernelSize_ = 7);
    Texture2D filter(const Image& src) const;
};
