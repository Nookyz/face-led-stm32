#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>

#include "app/Config.hpp"
#include "comm/SerialPort.hpp"
#include "logic/LedState.hpp"
#include "vision/Camera.hpp"
#include "vision/FaceDetector.hpp"

static void drawOverlay(cv::Mat &frame, const std::vector<cv::Rect> &boxes, bool ledOn)
{
  for (const auto &box : boxes)
    cv::rectangle(frame, box, cv::Scalar(0, 255, 0), 2);

  cv::putText(frame, ledOn ? "LED ON" : "LED OFF", cv::Point(20, 40),
              cv::FONT_HERSHEY_SIMPLEX, 1.0,
              ledOn ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255), 2);
}

int main()
{
  std::cout << "=== OpenCV FACE DETECTION ===" << std::endl;

  Camera camera;
  if (!camera.open())
  {
    std::cerr << "ERROR: Cannot open camera!" << std::endl;
    return -1;
  }

  FaceDetector detector;
  if (!detector.load(config::kModelPath))
    return -2;

  std::cout << "Model loaded. ESC to exit." << std::endl;

  SerialPort serial;
  if (!serial.open(config::kSerialPort, config::kSerialBaud))
    std::cerr << "WARNING: Cannot open " << config::kSerialPort
              << ". Running without STM32." << std::endl;
  else
    std::cout << "Serial port opened." << std::endl;
  serial.sendByte(config::kLedOffByte);

  LedState led(config::kHoldTime);
  cv::Mat frame;
  auto lastSent = std::chrono::steady_clock::now();

  while (true)
  {
    if (!camera.read(frame))
    {
      std::cerr << "ERROR: Cannot read frame!" << std::endl;
      break;
    }

    std::vector<cv::Rect> boxes = detector.detect(frame);

    bool changed = led.update(!boxes.empty());
    auto now = std::chrono::steady_clock::now();

    if (changed || now - lastSent >= config::kHeartbeatInterval)
    {
      serial.sendByte(led.isOn() ? config::kLedOnByte : config::kLedOffByte);
      lastSent = now;
    }

    if (changed)
      std::cout << (led.isOn() ? "FACE: yes (LED ON)" : "FACE: no (LED OFF)") << std::endl;

    drawOverlay(frame, boxes, led.isOn());
    cv::imshow(config::kWindowTitle, frame);

    if (cv::waitKey(1) == 27)
    {
      std::cout << "ESC pressed. Closing..." << std::endl;
      break;
    }

    if (cv::getWindowProperty(config::kWindowTitle, cv::WND_PROP_VISIBLE) < 1)
    {
      std::cout << "Window closed. Closing..." << std::endl;
      break;
    }
  }

  serial.sendByte(config::kLedOffByte);
  serial.close();
  camera.release();
  cv::destroyAllWindows();
  std::cout << "Program finished." << std::endl;
  return 0;
}