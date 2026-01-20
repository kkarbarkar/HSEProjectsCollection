#pragma once

#include "../filter.h"

class EdgeDetection : public Filter {
    double threshold_;

public:
    explicit EdgeDetection(double threshold);

    void Apply(Image &image) const override;
};
