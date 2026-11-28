
cmake_minimum_required(VERSION 3.20)

project(ImageProcessingEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(
    ImageProcessingEngine 
    main.cpp 
    src/Image.cpp 
    src/ImageProcessor.cpp
    src/ImageIO.cpp
    src/Convolution.cpp
)

target_include_directories(
    ImageProcessingEngine PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    ImageProcessingEngine PRIVATE
    ${OpenCV_LIBS}
)

message(STATUS "OpenCV Version: ${OpenCV_VERSION}")
message(STATUS "OpenCV Include: ${OpenCV_INCLUDE_DIRS}")
