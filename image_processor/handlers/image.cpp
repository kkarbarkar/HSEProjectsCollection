#include "image.h"

#include <algorithm>
#include <stdexcept>

Image::Image(const size_t width, const size_t height)
    : width_(width), height_(height), pixels_(std::make_shared<Pixel[]>(width * height)) {
}

Image::Image(const Image &other)
    : width_(other.width_),
      height_(other.height_),
      pixels_(new Pixel[other.width_ * other.height_], std::default_delete<Pixel[]>()) {
    std::copy(other.pixels_.get(), other.pixels_.get() + width_ * height_, pixels_.get());
}

Image &Image::operator=(const Image &other) {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        pixels_.reset(new Pixel[width_ * height_]);
        std::copy(other.pixels_.get(), other.pixels_.get() + width_ * height_, pixels_.get());
    }
    return *this;
}

Image::Image(Image &&other) noexcept : width_(other.width_), height_(other.height_), pixels_(std::move(other.pixels_)) {
    other.width_ = 0;
    other.height_ = 0;
}

Image &Image::operator=(Image &&other) noexcept {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        pixels_ = std::move(other.pixels_);
        other.width_ = 0;
        other.height_ = 0;
    }
    return *this;
}

size_t Image::GetWidth() const {
    return width_;
};

size_t Image::GetHeight() const {
    return height_;
}

void Image::ChangeImage(std::shared_ptr<Pixel[]> new_pixels, const size_t new_width, const size_t new_height) {
    pixels_ = std::move(new_pixels);
    width_ = new_width;
    height_ = new_height;
}

void Image::SetPixel(const size_t x, const size_t y, const Pixel &color) {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Coordinates are out of range");
    }
    pixels_[static_cast<ptrdiff_t>(y * width_ + x)] = color;
}

Pixel Image::GetPixel(int x, int y) const {
    x = std::clamp(x, 0, static_cast<int>(width_) - 1);
    y = std::clamp(y, 0, static_cast<int>(height_) - 1);
    return pixels_[static_cast<ptrdiff_t>(y * width_ + x)];
}
