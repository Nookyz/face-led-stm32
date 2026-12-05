#pragma once

#include <opencv2/opencv.hpp>

class Camera
{
public:
  bool open();
  bool read(cv::Mat &frame); // returns a mirrored frame
  void release();

private:
  cv::VideoCapture capture_;
};