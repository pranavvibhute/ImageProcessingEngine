#pragma once
#include "Image.h"
#include <string>

class ImageIO{
    public:
        static Image load(const std::string& filename);
        static void save(const Image& image, const std::string& filename);
};