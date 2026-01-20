#pragma once

#include "../filter.h"

class Crystallize : public Filter {
    static constexpr int DefaultRadiusValue = 20;

    int radius_ = DefaultRadiusValue;

public:
    explicit Crystallize(int radius);

    void Apply(Image &image) const override;
};
