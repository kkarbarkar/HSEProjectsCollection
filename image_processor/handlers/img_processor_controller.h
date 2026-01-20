#pragma once

#include "bmp_manager.h"
#include "../filters/filter_factory.h"
#include <vector>
#include <memory>
#include <string>

class ImageProcessorController {
    std::string input_file_;
    std::string output_file_;
    std::vector<FilterInfo> filters_info_;
    std::vector<std::unique_ptr<Filter>> filters_;

    void ParseArguments(int argc, char* argv[]);
    void CreateFilters();
    void ApplyFilters(Image& image) const;

public:
    void Process(int argc, char* argv[]);
};