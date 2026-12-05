#include "vision/FaceDetector.hpp"
#include "app/Config.hpp"

#include <iostream>

bool FaceDetector::load(const std::string &modelPath)
{
  try
  {
    detector_ = cv::FaceDetectorYN::create(modelPath, "", config::kDetectSize,
                                           config::kScoreThreshold,
                                           config::kNmsThreshold,
                                           config::kTopK);
  }
  catch (const cv::Exception &e)
  {
    std::cerr << "ERROR: Cannot load model: " << e.what() << std::endl;
    return false;
  }
  return true;
}

std::vector<cv::Rect> FaceDetector::detect(const cv::Mat &frame)
{
  cv::resize(frame, small_, config::kDetectSize);
  detector_->detect(small_, faces_);

  std::vector<cv::Rect> boxes;
  double scale = static_cast<double>(frame.cols) / config::kDetectSize.width;
  for (int i = 0; i < faces_.rows; ++i)
  {
    boxes.emplace_back(
        static_cast<int>(faces_.at<float>(i, 0) * scale),
        static_cast<int>(faces_.at<float>(i, 1) * scale),
        static_cast<int>(faces_.at<float>(i, 2) * scale),
        static_cast<int>(faces_.at<float>(i, 3) * scale));
  }
  return boxes;
}