#include "bmp_manager.h"

#include <vector>
#include <stdexcept>
#include <iostream>

Image BMPReader::Read(const std::string &filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("File can not be opened");
    }

    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;

    file.read(reinterpret_cast<char *>(&file_header), sizeof(file_header));
    file.read(reinterpret_cast<char *>(&info_header), sizeof(info_header));

    if (file_header.file_type != bmp::Signature) {
        throw std::runtime_error("Input type of file not BMP");
    }

    if (info_header.bit_count != bmp::BitsPerPixel || info_header.compression != bmp::Compression) {
        throw std::runtime_error("Input file format not 24-bits without compression");
    }

    const size_t width = info_header.width;
    const size_t height = info_header.height;
    const size_t aligned_size = ((Three * width + Three) / Four) * Four;
    std::vector<uint8_t> pixel_data(aligned_size * height);

    file.seekg(file_header.offset_data, std::ios::beg);
    file.read(reinterpret_cast<char *>(pixel_data.data()), static_cast<std::streamsize>(pixel_data.size()));

    auto pixels = std::make_shared<Pixel[]>(width * height);

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            const size_t file_offset = y * aligned_size + x * Three;
            const ptrdiff_t image_offset = static_cast<std::ptrdiff_t>((height - 1 - y) * width + x);
            pixels[image_offset] = {pixel_data[file_offset + 2], pixel_data[file_offset + 1], pixel_data[file_offset]};
        }
    }

    Image image(width, height);
    image.ChangeImage(pixels, width, height);
    return image;
}

void BMPWriter::Write(const std::string &filename, const Image &image) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("File can not be created");
    }

    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();
    const size_t aligned_size = ((Three * width + Three) / Four) * Four;
    std::vector<uint8_t> pixel_data(aligned_size * height, 0);

    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;
    file_header.file_type = bmp::Signature;
    file_header.file_size = sizeof(file_header) + sizeof(info_header) + pixel_data.size();
    file_header.offset_data = sizeof(file_header) + sizeof(info_header);

    info_header.header_size = sizeof(info_header);
    info_header.width = static_cast<int32_t>(width);
    info_header.height = static_cast<int32_t>(height);
    info_header.planes = 1;
    info_header.bit_count = bmp::BitsPerPixel;
    info_header.compression = bmp::Compression;
    info_header.size_image = pixel_data.size();

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            const size_t file_offset = (height - 1 - y) * aligned_size + x * Three;
            Pixel pixel = image.GetPixel(static_cast<int>(x), static_cast<int>(y));
            pixel_data[file_offset + 2] = pixel.red;
            pixel_data[file_offset + 1] = pixel.green;
            pixel_data[file_offset] = pixel.blue;
        }
    }

    file.write(reinterpret_cast<const char *>(&file_header), sizeof(file_header));
    file.write(reinterpret_cast<const char *>(&info_header), sizeof(info_header));
    file.write(reinterpret_cast<char *>(pixel_data.data()), static_cast<std::streamsize>(pixel_data.size()));
}
