#include "negative.h"

void Negative::Apply(Image& image) const {
    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            Pixel pixel = image.GetPixel(static_cast<int>(x), static_cast<int>(y));
            const uint8_t neg_blue = MaxValue - pixel.blue;
            const uint8_t neg_green = MaxValue - pixel.green;
            const uint8_t neg_red = MaxValue - pixel.red;

            image.SetPixel(x, y, {neg_red, neg_green, neg_blue});
        }
    }
}
