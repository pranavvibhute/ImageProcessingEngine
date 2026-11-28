#pragma once

#include "Image.h"
#include <vector>

class Convolution {
    public:
        static Image apply(const Image& input, const std::vector<std::vector<float>>& kernel);
};