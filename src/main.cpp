#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

int main()
{
  std::cout << "=== OpenCV CAMERA TEST ===" << std::endl;

  cv::VideoCapture camera(0, cv::CAP_MSMF);

  if (!camera.isOpened())
  {
    std::cerr << "ERROR: Cannot open camera!" << std::endl;
    return -1;
  }

  std::cout << "Camera opened successfully!" << std::endl;

  // Order changed: resolution first, then format, then FPS
  camera.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
  camera.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
  camera.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
  camera.set(cv::CAP_PROP_FPS, 30);

  int fcc = static_cast<int>(camera.get(cv::CAP_PROP_FOURCC));
  std::string fccStr;
  for (int i = 0; i < 4; ++i)
    fccStr += static_cast<char>((fcc >> (8 * i)) & 0xFF);

  std::cout << "Format: " << fccStr << std::endl;
  std::cout << "Width: " << camera.get(cv::CAP_PROP_FRAME_WIDTH) << std::endl;
  std::cout << "Height: " << camera.get(cv::CAP_PROP_FRAME_HEIGHT) << std::endl;
  std::cout << "FPS (driver): " << camera.get(cv::CAP_PROP_FPS) << std::endl;

  cv::Mat frame;
  int frameCount = 0;
  int64 tStart = cv::getTickCount();

  std::cout << "Starting video stream..." << std::endl;

  while (true)
  {
    bool success = camera.read(frame);

    if (!success || frame.empty())
    {
      std::cerr << "ERROR: Cannot read frame!" << std::endl;
      break;
    }

    ++frameCount;
    double elapsed = (cv::getTickCount() - tStart) / cv::getTickFrequency();
    if (elapsed >= 1.0)
    {
      std::cout << "Real FPS: " << frameCount / elapsed << std::endl;
      frameCount = 0;
      tStart = cv::getTickCount();
    }

    cv::imshow("My Webcam - OpenCV", frame);

    int key = cv::waitKey(1);

    if (key == 27)
    {
      std::cout << "ESC pressed. Closing..." << std::endl;
      break;
    }
  }

  camera.release();
  cv::destroyAllWindows();

  std::cout << "Program finished." << std::endl;

  return 0;
}