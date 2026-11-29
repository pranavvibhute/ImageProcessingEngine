#pragma once

#include "Image.h"
#include <vector>
#include <cstddef>

class Convolution {
    public:
        static Image apply(const Image& input, const std::vector<std::vector<float>>& kernel);
        static Image applyParallel(const Image& input, const std::vector<std::vector<float>>& kernel, size_t threadCount);
};