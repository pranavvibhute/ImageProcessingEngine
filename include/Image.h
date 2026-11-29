#pragma once

#include <vector>
#include <cstdint>
#include <stdexcept>

class Image{
    private:
        int width;
        int height;
        int channels;

        std::vector<uint8_t> pixels;

    public:
        Image(int w, int h, int c);

        int getWidth() const;
        int getHeight() const;
        int getChannels() const;

        uint8_t& at(int x, int y, int channel);
        const uint8_t& at(int x, int y, int channel) const;
        uint8_t* data();
        const uint8_t* data() const;
};