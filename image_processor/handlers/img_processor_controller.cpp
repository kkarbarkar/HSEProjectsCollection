#include "img_processor_controller.h"

#include <iostream>
#include <stdexcept>

void ImageProcessorController::Process(const int argc, char* argv[]) {
    ParseArguments(argc, argv);
    CreateFilters();

    Image image = BMPReader::Read(input_file_);
    ApplyFilters(image);
    BMPWriter::Write(output_file_, image);
}

void ImageProcessorController::ParseArguments(const int argc, char* argv[]) {
    if (argc < 3) {
        throw std::invalid_argument("Not enough arguments");
    }

    input_file_ = argv[1];
    output_file_ = argv[2];

    for (int i = 3; i < argc; ++i) {
        if (argv[i][0] == '-') {
            FilterInfo filter;
            filter.name = argv[i] + 1;

            while (i + 1 < argc && argv[i + 1][0] != '-') {
                filter.parameters.push_back(argv[++i]);
            }

            filters_info_.push_back(filter);
        }
    }
}

void ImageProcessorController::CreateFilters() {
    for (const auto& filter_info : filters_info_) {
        filters_.push_back(FilterFactory::CreateFilter(filter_info));
    }
}

void ImageProcessorController::ApplyFilters(Image& image) const {
    for (const auto& filter : filters_) {
        filter->Apply(image);
    }
}