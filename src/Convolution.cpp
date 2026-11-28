
#include "Convolution.h"

#include <stdexcept>
#include <algorithm>
#include <cmath>

Image Convolution::apply(
    const Image& input,
    const std::vector<std::vector<float>>& kernel)
{
    const int kernelHeight = static_cast<int>(kernel.size());

    if (kernelHeight == 0)
        throw std::invalid_argument("Kernel cannot be empty");

    const int kernelWidth = static_cast<int>(kernel[0].size());

    if (kernelWidth == 0 ||
        kernelHeight % 2 == 0 ||
        kernelWidth % 2 == 0)
    {
        throw std::invalid_argument("Kernel dimensions must be odd");
    }

    for (const auto& row : kernel)
    {
        if (static_cast<int>(row.size()) != kernelWidth)
            throw std::invalid_argument("Kernel must be rectangular");
    }

    const int width = input.getWidth();
    const int height = input.getHeight();
    const int channels = input.getChannels();

    Image output(width, height, channels);

    const int offsetX = kernelWidth / 2;
    const int offsetY = kernelHeight / 2;

    // Process image pixels
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            for (int c = 0; c < channels; ++c)
            {
                float sum = 0.0f;

                // Kernel traversal
                for (int ky = 0; ky < kernelHeight; ++ky)
                {
                    const int pixelY = y + ky - offsetY;

                    if (pixelY < 0 || pixelY >= height)
                        continue;

                    for (int kx = 0; kx < kernelWidth; ++kx)
                    {
                        const int pixelX = x + kx - offsetX;

                        if (pixelX < 0 || pixelX >= width)
                            continue;

                        sum += input.at(pixelX, pixelY, c)
                             * kernel[ky][kx];
                    }
                }

                const int value = std::clamp(
                    static_cast<int>(std::round(sum)),
                    0,
                    255
                );

                output.at(x, y, c) =
                    static_cast<uint8_t>(value);
            }
        }
    }

    return output;
}
