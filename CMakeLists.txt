
cmake_minimum_required(VERSION 3.20)

project(OpenCV_STM32 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Show OpenCV information
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV include: ${OpenCV_INCLUDE_DIRS}")

# Create executable
add_executable(OpenCV_STM32
    src/main.cpp
    src/vision/Camera.cpp
    src/vision/FaceDetector.cpp
    src/comm/SerialPort.cpp
    src/logic/LedState.cpp
)

# Includes are written relative to src/, e.g. "vision/Camera.hpp"
target_include_directories(OpenCV_STM32 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Include OpenCV headers
target_include_directories(OpenCV_STM32 PRIVATE
    ${OpenCV_INCLUDE_DIRS}
)

# Link OpenCV libraries
target_link_libraries(OpenCV_STM32 PRIVATE
    ${OpenCV_LIBS}
)

# Copy OpenCV DLLs next to the exe after each build
add_custom_command(TARGET OpenCV_STM32 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "C:/opencv_x64/opencv/build/x64/vc16/bin/opencv_world510$<$<CONFIG:Debug>:d>.dll"
        "C:/opencv_x64/opencv/build/x64/vc16/bin/opencv_videoio_msmf510_64$<$<CONFIG:Debug>:d>.dll"
        "$<TARGET_FILE_DIR:OpenCV_STM32>"
)

# Copy face detection model next to the exe after each build
add_custom_command(TARGET OpenCV_STM32 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:OpenCV_STM32>/models"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/models/face_detection_yunet_2023mar.onnx"
        "$<TARGET_FILE_DIR:OpenCV_STM32>/models/"
)