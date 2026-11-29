
#include "Convolution.h"

#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <thread>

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

    const uint8_t* inputData = input.data();
    uint8_t* outputData = output.data();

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

                        const size_t index = (static_cast<size_t>(pixelY) * width + pixelX) * channels + c;
                        sum += inputData[index] * kernel[ky][kx];
                    }
                }

                const size_t outputIndex = (static_cast<size_t>(y) * width + x) * channels + c;

                const int value = std::clamp(
                    static_cast<int>(std::round(sum)),
                    0,
                    255
                );

                outputData[outputIndex] = static_cast<uint8_t>(value);
            }
        }
    }

    return output;
}

Image Convolution::applyParallel(const Image& input, const std::vector<std::vector<float>>& kernel, size_t threadCount){
    // Validate kernel
    const int kernelHeight = static_cast<int>(kernel.size());

    if (kernelHeight == 0)
        throw std::invalid_argument("Kernel cannot be empty");

    const int kernelWidth = static_cast<int>(kernel[0].size());

    if (kernelWidth == 0 ||
        kernelHeight % 2 == 0 ||
        kernelWidth % 2 == 0)
    {
        throw std::invalid_argument(
            "Kernel dimensions must be odd"
        );
    }

    for (const auto& row : kernel)
    {
        if (static_cast<int>(row.size()) != kernelWidth)
            throw std::invalid_argument(
                "Kernel must be rectangular"
            );
    }

    if (threadCount == 0)
        throw std::invalid_argument(
            "Thread count must be greater than zero"
        );

    const int width = input.getWidth();
    const int height = input.getHeight();
    const int channels = input.getChannels();

    Image output(width, height, channels);

    const uint8_t* inputData = input.data();
    uint8_t* outputData = output.data();

    const int offsetX = kernelWidth / 2;
    const int offsetY = kernelHeight / 2;

    // Do not create more threads than image rows.
    const size_t actualThreads =
        std::min(threadCount, static_cast<size_t>(height));

    const int rowsPerThread =
        height / static_cast<int>(actualThreads);

    const int remainingRows =
        height % static_cast<int>(actualThreads);

    std::vector<std::thread> workers;

    int startY = 0;

    for (size_t t = 0; t < actualThreads; ++t)
    {
        const int extraRow = (t < static_cast<size_t>(remainingRows)) ? 1 : 0;

        const int endY = startY + rowsPerThread + extraRow;

        workers.emplace_back([&, startY, endY]()
        {
            for (int y = startY; y < endY; ++y)
            {
                for (int x = 0; x < width; ++x)
                {
                    for (int c = 0; c < channels; ++c)
                    {
                        float sum = 0.0f;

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

                                const size_t index =
                                    (static_cast<size_t>(pixelY) * width
                                     + pixelX) * channels + c;

                                sum += inputData[index] * kernel[ky][kx];
                            }
                        }

                        const size_t outputIndex =
                            (static_cast<size_t>(y) * width + x)
                            * channels + c;

                        const int value = std::clamp(
                            static_cast<int>(std::round(sum)),
                            0,
                            255
                        );

                        outputData[outputIndex] =
                            static_cast<uint8_t>(value);
                    }
                }
            }
        });

        startY = endY;
    }

    // Wait for every worker to finish.
    for (auto& worker : workers)
    {
        worker.join();
    }

    return output;
}