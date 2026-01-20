#pragma once

#include "../handlers/image.h"

#include <vector>

class Filter {
public:
    virtual ~Filter() = default;
    virtual void Apply(Image& image) const = 0;
    void Multiplication(Image& image, const std::vector<std::vector<double>>& matrix) const;
};