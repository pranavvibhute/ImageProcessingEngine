
#include <iostream>
#include <vector>
#include <exception>
#include <chrono>

#include "Image.h"
#include "ImageProcessor.h"
#include "ImageIO.h"
#include "Convolution.h"

int main()
{
    try
    {
        std::cout << "IMAGE PROCESSING ENGINE\n";
        std::cout << "-----------------------\n";

        // Load original photograph
        Image original =
            ImageIO::load("samples/input/input.jpg");

        std::cout << "Image loaded successfully!\n";

        // Convert to grayscale
        Image grayscale =
            ImageProcessor::toGrayscale(original);

        std::cout << "Grayscale conversion completed!\n";
        std::cout << "Image dimensions: "
          << grayscale.getWidth() << " x "
          << grayscale.getHeight() << "\n";

        ImageIO::save(
            grayscale,
            "samples/output/grayscale.jpg"
        );
        std::cout << "Grayscale image saved!\n";
        std::cout.flush();

        // Define 3x3 box blur kernel
        std::vector<std::vector<float>> blurKernel =
        {
            {1.0f / 9, 1.0f / 9, 1.0f / 9},
            {1.0f / 9, 1.0f / 9, 1.0f / 9},
            {1.0f / 9, 1.0f / 9, 1.0f / 9}
        };

        std::cout << "Starting convolution...\n";
        std::cout.flush();
        auto start = std::chrono::high_resolution_clock::now();

        // Apply convolution
        Image blurred =
            Convolution::apply(original, blurKernel);
        auto end = std::chrono::high_resolution_clock::now();

        double elapsed =
            std::chrono::duration<double, std::milli>(end - start).count();

        std::cout << "Convolution finished!\n";
        std::cout << "Processing time: " << elapsed << " ms\n";
        std::cout << "Convolution completed!\n";
        std::cout.flush();

        // Save blurred image
        ImageIO::save(
            blurred,
            "samples/output/blurred.jpg"
        );

        std::cout << "Blurred image saved successfully!\n";


// Sharpening kernel
std::vector<std::vector<float>> sharpenKernel =
{
    { 0, -1,  0 },
    {-1,  5, -1 },
    { 0, -1,  0 }
};

// Apply sharpening
std::cout << "Starting sharpening...\n";

auto sharpenStart = std::chrono::steady_clock::now();

Image sharpened = Convolution::apply(original, sharpenKernel);

auto sharpenEnd = std::chrono::steady_clock::now();

double sharpenTime =
    std::chrono::duration<double, std::milli>(
        sharpenEnd - sharpenStart
    ).count();

std::cout << "Sharpening completed!\n";
std::cout << "Sharpening time: " << sharpenTime << " ms\n";

// Save result
ImageIO::save(
    sharpened,
    "samples/output/sharpened.jpg"
);

std::cout << "Sharpened image saved successfully!\n";

    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
