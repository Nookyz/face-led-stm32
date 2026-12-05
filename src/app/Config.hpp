#pragma once

#include <chrono>
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

namespace config
{
  // Camera
  inline constexpr int kCameraIndex = 0;
  inline constexpr int kCameraBackend = cv::CAP_MSMF;
  inline constexpr int kCameraWidth = 1280;
  inline constexpr int kCameraHeight = 720;
  inline constexpr int kCameraFps = 30;

  // Face detector
  inline constexpr const char *kModelPath = "models/face_detection_yunet_2023mar.onnx";
  inline const cv::Size kDetectSize(640, 360);
  inline constexpr float kScoreThreshold = 0.7f;
  inline constexpr float kNmsThreshold = 0.3f;
  inline constexpr int kTopK = 5000;

  // Serial port (change the port number here if it changes)
  inline constexpr const char *kSerialPort = "\\\\.\\COM3";
  inline constexpr unsigned long kSerialBaud = 115200;

  // LED protocol: one byte per state change
  inline constexpr char kLedOnByte = '1';
  inline constexpr char kLedOffByte = '0';

  // LED turns off this long after the face disappears
  inline constexpr std::chrono::milliseconds kHoldTime{500};

  inline constexpr const char *kWindowTitle = "Face Detection - OpenCV";
}