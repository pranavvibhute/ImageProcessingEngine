#pragma once
#include "Image.h"

class ImageProcessor{
    public:
    static Image toGrayscale(const Image& input);

    static Image threshold(const Image& input, uint8_t thresholdValue);

    static Image sobelEdgeDetection(const Image& input);
};