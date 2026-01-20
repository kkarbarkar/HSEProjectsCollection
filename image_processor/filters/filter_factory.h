#pragma once

#include "filter.h"
#include "samples/crop.h"
#include "samples/grayscale.h"
#include "samples/negative.h"
#include "samples/sharpening.h"
#include "samples/edge_detection.h"
#include "samples/gaussian_blur.h"
#include "samples/crystallize.h"

#include <memory>
#include <vector>
#include <string>
#include <stdexcept>

struct FilterInfo {
    std::string name;
    std::vector<std::string> parameters;
};

class FilterFactory {
public:
    static std::unique_ptr<Filter> CreateFilter(const FilterInfo& filter);
};
