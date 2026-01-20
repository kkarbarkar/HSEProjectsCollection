#include "crop.h"

Crop::Crop(const size_t width, const size_t height) : width_(width), height_(height) {
}

void Crop::Apply(Image& image) const {
    const size_t new_width = std::min(width_, image.GetWidth());
    const size_t new_height = std::min(height_, image.GetHeight());
    const std::shared_ptr<Pixel[]> new_pixels(new Pixel[new_width * new_height]);

    for (size_t y = 0; y < new_height; ++y) {
        for (size_t x = 0; x < new_width; ++x) {
            new_pixels[static_cast<ptrdiff_t>(y * new_width + x)] =
                image.GetPixel(static_cast<int>(x), static_cast<int>(y));
        }
    }

    image = Image(new_width, new_height);
    image.ChangeImage(new_pixels, new_width, new_height);
}
