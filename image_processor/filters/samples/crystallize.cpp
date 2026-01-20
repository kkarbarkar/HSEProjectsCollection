#include "crystallize.h"

#include <algorithm>

Crystallize::Crystallize(const int radius) : radius_(radius) {
}

void Crystallize::Apply(Image& image) const {
    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();

    for (int y = 0; y < height; y += radius_) {
        for (int x = 0; x < width; x += radius_) {
            constexpr int Bound = 255;
            Pixel new_pixel;
            int counter = 0;

            for (int dy = -radius_ / 2; dy <= radius_ / 2; ++dy) {
                for (int dx = -radius_ / 2; dx <= radius_ / 2; ++dx) {
                    Pixel pixel = image.GetPixel(x + dx, y + dy);
                    new_pixel.red += pixel.red;
                    new_pixel.green += pixel.green;
                    new_pixel.blue += pixel.blue;
                    ++counter;
                }
            }

            new_pixel = {static_cast<uint8_t>(std::clamp(new_pixel.red / counter, 0, Bound)),
                         static_cast<uint8_t>(std::clamp(new_pixel.green / counter, 0, Bound)),
                         static_cast<uint8_t>(std::clamp(new_pixel.blue / counter, 0, Bound))};

            for (int dy = -radius_ / 2; dy <= radius_ / 2; ++dy) {
                for (int dx = -radius_ / 2; dx <= radius_ / 2; ++dx) {
                    if (x >= 0 && x < width && y >= 0 && y < height) {
                        image.SetPixel(x + dx, y + dy, new_pixel);
                    }
                }
            }
        }
    }
}
