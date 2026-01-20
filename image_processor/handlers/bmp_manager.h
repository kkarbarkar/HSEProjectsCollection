#pragma once

#include "image.h"

#include <fstream>

namespace bmp {
constexpr uint16_t Signature = 0x4D42;
constexpr uint16_t BitsPerPixel = 24;
constexpr uint32_t Compression = 0;
}  // namespace bmp

static constexpr int Three = 3;
static constexpr int Four = 4;

#pragma pack(push, 1)
struct BITMAPFILEHEADER {
    uint16_t file_type;
    uint32_t file_size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t offset_data;
};

struct BITMAPINFOHEADER {
    uint32_t header_size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t size_image;
    int32_t x_pels_per_meter;
    int32_t y_pels_per_meter;
    uint32_t clr_used;
    uint32_t clr_important;
};
#pragma pack(pop)

class BMPReader {
public:
    static Image Read(const std::string &filename);
};

class BMPWriter {
public:
    static void Write(const std::string &filename, const Image &image);
};
