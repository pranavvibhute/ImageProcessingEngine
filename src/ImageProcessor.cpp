
#include "ImageProcessor.h"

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
