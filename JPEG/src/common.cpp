#include "../include/common.h"

#include <algorithm>
#include <vector>

void split_Comp(const cv::Mat &ycbcr, JPEG_Comp &Y, JPEG_Comp &Cb,
                JPEG_Comp &Cr) {
  std::vector<cv::Mat> planes;
  cv::split(ycbcr, planes);

  Y.data = planes[0];
  Cb.data = planes[1];
  Cr.data = planes[2];

  Y.w = Y.data.cols;
  Y.h = Y.data.rows;
  Cb.w = Cb.data.cols;
  Cb.h = Cb.data.rows;
  Cr.w = Cr.data.cols;
  Cr.h = Cr.data.rows;
}

void merge_Comp(const JPEG_Comp &Y, const JPEG_Comp &Cb, const JPEG_Comp &Cr,
                cv::Mat &ycbcr) {
  std::vector<cv::Mat> planes = {Y.data, Cb.data, Cr.data};
  cv::merge(planes, ycbcr);
}

void d_sample(JPEG_Comp &comp, int f) {
  if (f <= 1 || comp.data.empty())
    return;

  int new_w = std::max(1, comp.w / f);
  int new_h = std::max(1, comp.h / f);

  cv::Mat resized;
  cv::resize(comp.data, resized, cv::Size(new_w, new_h), 0, 0, cv::INTER_AREA);

  comp.data = resized;
  comp.w = new_w;
  comp.h = new_h;
}

void u_sample(JPEG_Comp &comp, int f) {
  if (f <= 1 || comp.data.empty())
    return;

  int new_w = comp.w * f;
  int new_h = comp.h * f;

  cv::Mat resized;
  cv::resize(comp.data, resized, cv::Size(new_w, new_h), 0, 0,
             cv::INTER_LINEAR);

  comp.data = resized;
  comp.w = new_w;
  comp.h = new_h;
}

void pad(JPEG_Comp &comp, int block_w, int block_h) {
  int pad_w, pad_h;

  pad_w = ((comp.w + block_w - 1) / block_w) * block_w;
  pad_h = ((comp.h + block_h - 1) / block_h) * block_h;

  cv::Mat new_mat(pad_h, pad_w, comp.data.type());

  int src_x, src_y;
  for (int j = 0; j < pad_h; j++) {
    for (int i = 0; i < pad_w; i++) {
      src_x = std::min(i, comp.w - 1);
      src_y = std::min(j, comp.h - 1);

      new_mat.at<uchar>(j, i) = comp.data.at<uchar>(src_y, src_x);
    }
  }

  comp.data = new_mat;
  comp.w = pad_w;
  comp.h = pad_h;
}

void l_shift(JPEG_Comp &comp) {
  if (comp.data.empty())
    return;

  comp.data.convertTo(comp.data, CV_32F, 1.0, -128.0);
}