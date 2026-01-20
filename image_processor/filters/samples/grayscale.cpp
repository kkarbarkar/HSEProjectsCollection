#include "grayscale.h"

#include <algorithm>

void Grayscale::Apply(Image& image) const {

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            constexpr double RedFactor = 0.299;
            constexpr double GreenFactor = 0.587;
            constexpr double BlueFactor = 0.114;
            constexpr double Bound = 255.0;

            Pixel pixel = image.GetPixel(static_cast<int>(x), static_cast<int>(y));
            double gray = RedFactor * pixel.red + GreenFactor * pixel.green + BlueFactor * pixel.blue;
            uint8_t gray_color = static_cast<uint8_t>(std::clamp(gray, 0.0, Bound));

            image.SetPixel(x, y, {gray_color, gray_color, gray_color});
        }
    }
}