#include "ImageProcessor.h"
#include "Convolution.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <vector>

Image ImageProcessor::toGrayscale(const Image& input)
{
    Image output(
        input.getWidth(),
        input.getHeight(),
        1
    );

    for (int y = 0; y < input.getHeight(); y++)
    {
        for (int x = 0; x < input.getWidth(); x++)
        {
            uint8_t blue  = input.at(x, y, 0);
            uint8_t green = input.at(x, y, 1);
            uint8_t red   = input.at(x, y, 2);

            uint8_t gray = static_cast<uint8_t>(
                0.114 * blue +
                0.587 * green +
                0.299 * red
            );

            output.at(x, y, 0) = gray;
        }
    }

    return output;
}

Image ImageProcessor::threshold(const Image& input, uint8_t thresholdValue){
    if(input.getChannels() != 1){
        throw std::invalid_argument(
            "Thresholding requires a grayscale image"
        );
    }

    Image output(input.getWidth(), input.getHeight(), 1);

    for(int y=0; y<input.getHeight(); y++){
        for(int x=0; x<input.getWidth(); x++){
            uint8_t pixel = input.at(x, y, 0);
            if(pixel > thresholdValue){
                output.at(x, y, 0) = 255;
            }
            else{
                output.at(x, y, 0) = 0;
            }
        }
    }

    return output;
}

Image ImageProcessor::sobelEdgeDetection(const Image& input){
    if(input.getChannels() != 1){
        throw std::invalid_argument("Sobel edge detection requires a grayscale image");
    }

    std::vector<std::vector<float>> kernelX =
    {
        {-1.0f,  0.0f,  1.0f},
        {-2.0f,  0.0f,  2.0f},
        {-1.0f,  0.0f,  1.0f}
    };

    std::vector<std::vector<float>> kernelY =
    {
        {-1.0f, -2.0f, -1.0f},
        { 0.0f,  0.0f,  0.0f},
        { 1.0f,  2.0f,  1.0f}
    };

    Image gradientX = Convolution::apply(input, kernelX);
    Image gradientY = Convolution::apply(input, kernelY);

    Image output(input.getWidth(), input.getHeight(), 1);

    for(int y=0; y<input.getHeight(); y++){
        for(int x=0; x<input.getWidth(); x++){
            float gx = gradientX.at(x, y, 0);
            float gy = gradientY.at(x, y, 0);

            float magnitude = std::sqrt(gx * gx + gy * gy);

            magnitude = std::clamp(magnitude, 0.0f, 255.0f);

            output.at(x, y, 0) = static_cast<uint8_t>(magnitude);
        }
    }
    return output;
}