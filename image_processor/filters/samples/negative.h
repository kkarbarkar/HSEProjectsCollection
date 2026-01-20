#pragma once

#include "../filter.h"

class Negative : public Filter {
public:
    static constexpr uint8_t MaxValue = 255;

    void Apply(Image& image) const override;
};