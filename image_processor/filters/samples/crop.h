#pragma once

#include "../filter.h"

class Crop : public Filter {
    size_t width_;
    size_t height_;

public:
    Crop(size_t width, size_t height);
    void Apply(Image& image) const override;
};
