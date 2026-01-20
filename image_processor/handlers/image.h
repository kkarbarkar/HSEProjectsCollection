#pragma once

#include <memory>

struct Pixel {
    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;
};

class Image {
    size_t width_;
    size_t height_;
    std::shared_ptr<Pixel[]> pixels_;

public:
    Image(size_t width, size_t height);
    Image(const Image &other);
    Image &operator=(const Image &other);
    Image(Image &&other) noexcept;
    Image &operator=(Image &&other) noexcept;

    size_t GetWidth() const;
    size_t GetHeight() const;

    void ChangeImage(std::shared_ptr<Pixel[]> new_pixels, size_t new_width, size_t new_height);
    void SetPixel(size_t x, size_t y, const Pixel &color);
    Pixel GetPixel(int x, int y) const;
};
