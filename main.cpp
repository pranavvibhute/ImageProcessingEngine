
#include <iostream>
#include <vector>
#include <thread>
#include <exception>
#include <algorithm>
#include <chrono>
#include <thread>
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

        // Apply thresholding
        std::cout << "Starting thresholding...\n";

        Image binary = ImageProcessor::threshold(grayscale, 128);

        ImageIO::save(
            binary,
            "samples/output/threshold.jpg"
        );

        std::cout << "Thresholding completed!\n";

        std::cout << "Starting Sobel edge detection...\n";

        auto sobelStart = std::chrono::steady_clock::now();

        Image edges = ImageProcessor::sobelEdgeDetection(grayscale);

        auto sobelEnd = std::chrono::steady_clock::now();

        double sobelTime =
            std::chrono::duration<double, std::milli>(
                sobelEnd - sobelStart
            ).count();

        ImageIO::save(
            edges,
            "samples/output/sobel_edges.jpg"
        );

        std::cout << "Sobel edge detection completed!\n";
        std::cout << "Sobel processing time: " << sobelTime << " ms\n";


        // Benchmark configuration
        const std::vector<size_t> threadCounts =
        {
            1, 2, 4, 8, 16, 20
        };

        const int warmupRuns = 2;
        const int benchmarkRuns = 10;

        volatile uint8_t benchmarkCheck = 0;

        // Benchmark single-threaded convolution
        auto benchmarkSerial = [&]()
        {
            Image result = Convolution::apply(
                grayscale,
                blurKernel
            );

            benchmarkCheck = result.at(
                grayscale.getWidth() / 2,
                grayscale.getHeight() / 2,
                0
            );
        };

        // Measure single-threaded execution
        for (int i = 0; i < warmupRuns; ++i)
        {
            benchmarkSerial();
        }

        auto serialStart = std::chrono::steady_clock::now();

        for (int i = 0; i < benchmarkRuns; ++i)
        {
            benchmarkSerial();
        }

        auto serialEnd = std::chrono::steady_clock::now();

        double serialTime =
            std::chrono::duration<double, std::milli>(
                serialEnd - serialStart
            ).count() / benchmarkRuns;

        std::cout << "\n===== PERFORMANCE BENCHMARK =====\n";

        std::cout << "Single-threaded average: "
                << serialTime << " ms\n";

        // Test different thread counts
        for (size_t threads : threadCounts)
        {
            auto parallelBenchmark = [&]()
            {
                Image result = Convolution::applyParallel(
                    grayscale,
                    blurKernel,
                    threads
                );

                benchmarkCheck = result.at(
                    grayscale.getWidth() / 2,
                    grayscale.getHeight() / 2,
                    0
                );
            };

            // Warm-up
            for (int i = 0; i < warmupRuns; ++i)
            {
                parallelBenchmark();
            }

            auto start = std::chrono::steady_clock::now();

            for (int i = 0; i < benchmarkRuns; ++i)
            {
                parallelBenchmark();
            }

            auto end = std::chrono::steady_clock::now();

            double averageTime =
                std::chrono::duration<double, std::milli>(
                    end - start
                ).count() / benchmarkRuns;

            double speedup = serialTime / averageTime;

            std::cout << "\nThreads: " << threads
                    << "\nAverage time: " << averageTime << " ms"
                    << "\nSpeedup: " << speedup << "x\n";
        }
    }
    catch(const std::exception& e){
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}


