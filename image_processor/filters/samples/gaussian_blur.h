#pragma once

#include "../filter.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

class GaussianBlur : public Filter {
    double sigma_;

public:
    explicit GaussianBlur(double sigma);
    std::vector<double> CreateKernel() const;
    void MultiplyKernel(const Image& original, Image& image, const std::vector<double>& kernel,
                        const bool is_horizontal) const;
    void Apply(Image& image) const override;
};
