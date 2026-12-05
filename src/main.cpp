#include <iostream>
#include <string>
#include <chrono>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect/face.hpp>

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

  camera.release();
  cv::destroyAllWindows();
  std::cout << "Program finished." << std::endl;
  return 0;
}