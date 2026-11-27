
#include <iostream>
#include "Image.h"
#include "ImageProcessor.h"
#include "ImageIO.h"

int main()
{
    std::cerr << "DEBUG: main() started!" << std::endl;
    try
    {
        std::cout << "IMAGE PROCESSING ENGINE\n";
        std::cout << "-----------------------\n";

        // Load a real image
        Image original = ImageIO::load("samples/input/input.jpg");

        std::cout << "Image loaded successfully!\n";
        std::cout << "Width: " << original.getWidth() << "\n";
        std::cout << "Height: " << original.getHeight() << "\n";

        // Convert to grayscale
        Image grayscale =
            ImageProcessor::toGrayscale(original);

        std::cout << "Grayscale conversion completed!\n";

        // Save grayscale image
        ImageIO::save(
            grayscale,
            "samples/output/grayscale.jpg"
        );

        std::cout << "Grayscale image saved successfully!\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
