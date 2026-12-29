#include <cstdlib>
#include <iostream>
#include <string>

#include "JPEG/include/decode.h"
#include "JPEG/include/encode.h"

int main(int argc, char **argv) {
  if (argc < 4) {
    std::cout << "Usage: codec encode <input> <output.jpg> [quality]\n"
              << "       codec decode <input.jpg> <output>\n";
    return 1;
  }

  std::string mode = argv[1];
  if (mode == "encode") {
    int quality = (argc > 4) ? std::atoi(argv[4]) : 95;
    return encode_jpeg(argv[2], argv[3], quality) ? 0 : 1;
  }
  if (mode == "decode") {
    return decode_jpeg(argv[2], argv[3]) ? 0 : 1;
  }

  return 1;
}
