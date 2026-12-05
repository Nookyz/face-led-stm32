#include <iostream>
#include <string>
#include <chrono>
#include <windows.h>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect/face.hpp>

// Serial port settings (change here if the port number changes)
static const char *SERIAL_PORT = "\\\\.\\COM3";
static const DWORD SERIAL_BAUD = 115200;

static HANDLE openSerial()
{
  HANDLE h = CreateFileA(SERIAL_PORT, GENERIC_WRITE, 0, nullptr,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return h;

  DCB dcb = {};
  dcb.DCBlength = sizeof(DCB);
  if (!GetCommState(h, &dcb))
  {
    CloseHandle(h);
    return INVALID_HANDLE_VALUE;
  }
  dcb.BaudRate = SERIAL_BAUD;
  dcb.ByteSize = 8;
  dcb.Parity = NOPARITY;
  dcb.StopBits = ONESTOPBIT;
  if (!SetCommState(h, &dcb))
  {
    CloseHandle(h);
    return INVALID_HANDLE_VALUE;
  }
  return h;
}

static void sendByte(HANDLE h, char c)
{
  if (h == INVALID_HANDLE_VALUE)
    return;
  DWORD written = 0;
  WriteFile(h, &c, 1, &written, nullptr);
}

int main()
{
  std::cout << "=== OpenCV FACE DETECTION ===" << std::endl;

  cv::VideoCapture camera(0, cv::CAP_MSMF);

  if (!camera.isOpened())
  {
    std::cerr << "ERROR: Cannot open camera!" << std::endl;
    return -1;
  }

  camera.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
  camera.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
  camera.set(cv::CAP_PROP_FPS, 30);

  const std::string modelPath = "models/face_detection_yunet_2023mar.onnx";
  const cv::Size detectSize(640, 360);

  cv::Ptr<cv::FaceDetectorYN> detector;
  try
  {
    detector = cv::FaceDetectorYN::create(modelPath, "", detectSize, 0.7f, 0.3f, 5000);
  }
  catch (const cv::Exception &e)
  {
    std::cerr << "ERROR: Cannot load model: " << e.what() << std::endl;
    return -2;
  }

  std::cout << "Model loaded. ESC to exit." << std::endl;

  HANDLE serial = openSerial();
  if (serial == INVALID_HANDLE_VALUE)
    std::cerr << "WARNING: Cannot open " << SERIAL_PORT << ". Running without STM32." << std::endl;
  else
    std::cout << "Serial port opened." << std::endl;
  sendByte(serial, '0');

  using clock = std::chrono::steady_clock;
  const auto holdTime = std::chrono::milliseconds(500);

  cv::Mat frame, small, faces;
  bool ledOn = false;
  auto lastSeen = clock::now() - holdTime;

  while (true)
  {
    if (!camera.read(frame) || frame.empty())
    {
      std::cerr << "ERROR: Cannot read frame!" << std::endl;
      break;
    }

    cv::flip(frame, frame, 1); // 1 = mirror horizontally
    cv::resize(frame, small, detectSize);
    detector->detect(small, faces);

    bool faceNow = !faces.empty() && faces.rows > 0;
    auto now = clock::now();

    if (faceNow)
      lastSeen = now;

    bool newLed = (now - lastSeen) < holdTime;

    if (newLed != ledOn)
    {
      ledOn = newLed;
      sendByte(serial, ledOn ? '1' : '0');
      std::cout << (ledOn ? "FACE: yes (LED ON)" : "FACE: no (LED OFF)") << std::endl;
    }

    double scale = static_cast<double>(frame.cols) / detectSize.width;
    for (int i = 0; i < faces.rows; ++i)
    {
      cv::Rect box(
          static_cast<int>(faces.at<float>(i, 0) * scale),
          static_cast<int>(faces.at<float>(i, 1) * scale),
          static_cast<int>(faces.at<float>(i, 2) * scale),
          static_cast<int>(faces.at<float>(i, 3) * scale));
      cv::rectangle(frame, box, cv::Scalar(0, 255, 0), 2);
    }

    cv::putText(frame, ledOn ? "LED ON" : "LED OFF", cv::Point(20, 40),
                cv::FONT_HERSHEY_SIMPLEX, 1.0,
                ledOn ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255), 2);

    cv::imshow("Face Detection - OpenCV", frame);

    if (cv::waitKey(1) == 27)
    {
      std::cout << "ESC pressed. Closing..." << std::endl;
      break;
    }
  }

  sendByte(serial, '0');
  if (serial != INVALID_HANDLE_VALUE)
    CloseHandle(serial);
  camera.release();
  cv::destroyAllWindows();
  std::cout << "Program finished." << std::endl;
  return 0;
}