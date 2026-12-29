#include "../include/decode.h"

#include <fstream>
#include <iterator>
#include <opencv2/opencv.hpp>
#include <vector>

bool decode_jpeg(const std::string &input_path, const std::string &output_path) {
  std::ifstream in(input_path, std::ios::binary);
  if (!in) {
    return false;
  }

  std::vector<uchar> buffer((std::istreambuf_iterator<char>(in)),
                            std::istreambuf_iterator<char>());
  if (buffer.empty()) {
    return false;
  }

  cv::Mat image = cv::imdecode(buffer, cv::IMREAD_COLOR);
  if (image.empty()) {
    return false;
  }

  return cv::imwrite(output_path, image);
}
