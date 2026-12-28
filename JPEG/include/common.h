#ifndef COM_H
#define COM_H

#include <opencv2/opencv.hpp>

struct Image {
public:
  cv::Mat data;
  int w = 0;
  int h = 0;
  int channels = 0;
};

struct JPEG_Comp {
public:
  cv::Mat data;
  int w = 0;
  int h = 0;
};

void split_Comp(const cv::Mat &ycbcr, JPEG_Comp &Y, JPEG_Comp &Cb,
                JPEG_Comp &Cr);

void merge_Comp(const JPEG_Comp &Y, const JPEG_Comp &Cb, const JPEG_Comp &Cr,
                cv::Mat &ycbcr);

void d_sample(JPEG_Comp &comp, int f);

void u_sample(JPEG_Comp &comp, int f);

void pad(JPEG_Comp &comp, int block_w, int block_h);

#endif
