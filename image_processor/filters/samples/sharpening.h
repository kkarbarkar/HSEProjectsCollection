#pragma once

#include "../filter.h"

class Sharpening : public Filter {
public:
    void Apply(Image& image) const override;
};