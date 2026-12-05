#include "vision/Camera.hpp"
#include "app/Config.hpp"

bool Camera::open()
{
  capture_.open(config::kCameraIndex, config::kCameraBackend);
  if (!capture_.isOpened())
    return false;

  capture_.set(cv::CAP_PROP_FRAME_WIDTH, config::kCameraWidth);
  capture_.set(cv::CAP_PROP_FRAME_HEIGHT, config::kCameraHeight);
  capture_.set(cv::CAP_PROP_FPS, config::kCameraFps);
  return true;
}

bool Camera::read(cv::Mat &frame)
{
  if (!capture_.read(frame) || frame.empty())
    return false;

  cv::flip(frame, frame, 1); // mirror horizontally
  return true;
}

void Camera::release()
{
  capture_.release();
}