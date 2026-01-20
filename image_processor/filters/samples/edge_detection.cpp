#include "edge_detection.h"
#include "grayscale.h"

EdgeDetection::EdgeDetection(const double threshold) : threshold_(threshold) {
}

void EdgeDetection::Apply(Image &image) const {
    const Grayscale grayscale;
    grayscale.Apply(image);

    const std::vector<std::vector<double> > matrix = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
    Multiplication(image, matrix);

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            constexpr uint8_t Bound = 255;
            const Pixel pixel = image.GetPixel(static_cast<int>(x), static_cast<int>(y));
            const uint8_t color = (pixel.red > threshold_ * Bound) ? Bound : 0;

            image.SetPixel(x, y, {color, color, color});
        }
    }
}