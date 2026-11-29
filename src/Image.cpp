#include "Image.h"

Image::Image(int w, int h, int c) : width(w), height(h), channels(c) {
    if(w <= 0 || h <= 0 || c <= 0){
        throw std::invalid_argument("Invalid image dimensions");
    }

    pixels.resize(static_cast<size_t>(width) * height * channels, 0);
}

int Image::getWidth() const {
    return width;
}

int Image::getHeight() const {
    return height;
}

int Image::getChannels() const {
    return channels;
}

uint8_t& Image::at(int x, int y, int channel){
    if(x < 0 || x >= width || y < 0 || y >= height || channel < 0 || channel >= channels){
        throw std::out_of_range("Pixel index out of range");
    }

    size_t index = (static_cast<size_t>(y) * width + x) * channels + channel;
    return pixels[index];
}

const uint8_t& Image::at(int x, int y, int channel) const {
    if(x < 0 || x >= width || y < 0 || y >= height || channel < 0 || channel >= channels){
        throw std::out_of_range("Pixel index out of range");
    }

    size_t index = (static_cast<size_t>(y) * width + x) * channels + channel;

    return pixels[index];
}

uint8_t* Image::data(){
    return pixels.data();
}

const uint8_t* Image::data() const{
    return pixels.data();
}