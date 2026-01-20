#include "filter.h"

#include <algorithm>

void Filter::Multiplication(Image& image, const std::vector<std::vector<double>>& matrix) const {
    const Image original = image;
    const size_t height = image.GetHeight();
    const size_t width = image.GetWidth();
    const int offset = static_cast<int>(matrix.size()) / 2;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            constexpr double Bound = 255;
            double red = 0;
            double green = 0;
            double blue = 0;

            for (int dy = -offset; dy <= offset; ++dy) {
                for (int dx = -offset; dx <= offset; ++dx) {
                    Pixel pixel = original.GetPixel(x + dx, y + dy);
                    red += pixel.red * matrix[dy + offset][dx + offset];
                    green += pixel.green * matrix[dy + offset][dx + offset];
                    blue += pixel.blue * matrix[dy + offset][dx + offset];
                }
            }

            image.SetPixel(
                x, y,
                {static_cast<uint8_t>(std::clamp(red, 0.0, Bound)), static_cast<uint8_t>(std::clamp(green, 0.0, Bound)),
                 static_cast<uint8_t>(std::clamp(blue, 0.0, Bound))});
        }
    }
}
