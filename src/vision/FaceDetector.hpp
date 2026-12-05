#pragma once

#include <string>
#include <vector>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect/face.hpp>

class FaceDetector
{
public:
  bool load(const std::string &modelPath);

  // Returns face boxes in the coordinates of the given frame
  std::vector<cv::Rect> detect(const cv::Mat &frame);

private:
  cv::Ptr<cv::FaceDetectorYN> detector_;
  cv::Mat small_;
  cv::Mat faces_;
};