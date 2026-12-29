#ifndef ENCODE_H
#define ENCODE_H

#include <string>

bool encode_jpeg(const std::string &input_path, const std::string &output_path,
                 int quality = 95);

#endif
