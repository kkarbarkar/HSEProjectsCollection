#include "gaussian_blur.h"

GaussianBlur::GaussianBlur(const double sigma) : sigma_(sigma) {
}

std::vector<double> GaussianBlur::CreateKernel() const {
    const int radius = std::ceil(3 * sigma_);
    const int size = 2 * radius + 1;
    std::vector<double> kernel(size);
    double sum = 0.0;

    for (int i = -radius; i <= radius; ++i) {
        kernel[i + radius] = std::exp(-(i * i) / (2 * sigma_ * sigma_));
        sum += kernel[i + radius];
    }

    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}

void GaussianBlur::MultiplyKernel(const Image& original, Image& image, const std::vector<double>& kernel,
                                  const bool is_horizontal) const {
    const size_t height = original.GetHeight();
    const size_t width = original.GetWidth();
    const int radius = std::ceil(3 * sigma_);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            constexpr double Bound = 255;
            double red = 0;
            double green = 0;
            double blue = 0;

            for (int delta = -radius; delta <= radius; ++delta) {
                Pixel pixel;
                if (is_horizontal) {
                    pixel = original.GetPixel(x + delta, y);
                } else {
                    pixel = original.GetPixel(x, y + delta);
                }

                red += pixel.red * kernel[delta + radius];
                green += pixel.green * kernel[delta + radius];
                blue += pixel.blue * kernel[delta + radius];
            }

            image.SetPixel(
                x, y,
                {static_cast<uint8_t>(std::clamp(red, 0.0, Bound)), static_cast<uint8_t>(std::clamp(green, 0.0, Bound)),
                 static_cast<uint8_t>(std::clamp(blue, 0.0, Bound))});
        }
    }
}

void GaussianBlur::Apply(Image& image) const {
    const std::vector<double> kernel = CreateKernel();
    Image original = image;
    MultiplyKernel(original, image, kernel, true);

    original = image;
    MultiplyKernel(original, image, kernel, false);
}
