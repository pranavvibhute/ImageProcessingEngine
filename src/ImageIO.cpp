#include "ImageIO.h"
#include <opencv2/opencv.hpp>
#include <stdexcept>

Image ImageIO::load(const std::string& filename){
    cv::Mat mat = cv::imread(filename, cv::IMREAD_COLOR);

    if(mat.empty()){
        throw std::runtime_error("Could not load image: " + filename);
    }

    Image image(mat.cols, mat.rows, 3);

    for(int y=0; y<mat.rows; y++){
        for(int x=0; x<mat.cols; x++){
            cv::Vec3b pixel = mat.at<cv::Vec3b>(y, x);

            image.at(x, y, 0) = pixel[0]; // blue
            image.at(x, y, 1) = pixel[1]; // green
            image.at(x, y, 2) = pixel[2]; // red
        }
    }

    return image;
}

void ImageIO::save(const Image& image, const std::string& filename){
    cv::Mat mat(
        image.getHeight(),
        image.getWidth(),
        CV_8UC3
    );

    if(image.getChannels() == 1){
        mat.create(image.getHeight(), image.getWidth(), CV_8UC1);

        for(int y=0; y<image.getHeight(); y++){
            for(int x=0; x<image.getHeight(); x++){
                mat.at<uchar>(y, x) = image.at(x, y, 0);
            }
        }
    }
    else if(image.getChannels() == 3){
        for(int y=0; y<image.getHeight(); y++){
            for(int x=0; x<image.getWidth(); x++){
                mat.at<cv::Vec3b>(y, x) = cv::Vec3b(
                    image.at(x, y, 0),
                    image.at(x, y, 1),
                    image.at(x, y, 2)
                );
            }
        }
    }
    else {
        throw std::runtime_error("Unsupported channel count");
    }

    if(!cv::imwrite(filename, mat)){
        throw std::runtime_error("Could not save image: " + filename);
    }
}