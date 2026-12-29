#include "../include/encode.h"

#include <fstream>
#include <opencv2/opencv.hpp>
#include <vector>

bool encode_jpeg(const std::string &input_path, const std::string &output_path,
                 int quality) {
  cv::Mat image = cv::imread(input_path, cv::IMREAD_COLOR);
  if (image.empty()) {
    return false;
  }

  std::vector<uchar> buffer;
  std::vector<int> params = {cv::IMWRITE_JPEG_QUALITY, quality};
  if (!cv::imencode(".jpg", image, buffer, params)) {
    return false;
  }

  std::ofstream out(output_path, std::ios::binary);
  if (!out) {
    return false;
  }

  out.write(reinterpret_cast<const char *>(buffer.data()),
            static_cast<std::streamsize>(buffer.size()));
  return out.good();
}
