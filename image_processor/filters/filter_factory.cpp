#include "filter_factory.h"
#include <iostream>

std::unique_ptr<Filter> FilterFactory::CreateFilter(const FilterInfo& filter) {
    if (filter.name == "crop") {
        if (filter.parameters.size() != 2) {
            throw std::invalid_argument("Crop filter requires 2 parameters");
        }

        size_t width = std::stoi(filter.parameters[0]);
        size_t height = std::stoi(filter.parameters[1]);

        return std::make_unique<Crop>(width, height);
    }

    if (filter.name == "gs") {

        return std::make_unique<Grayscale>();
    }

    if (filter.name == "neg") {

        return std::make_unique<Negative>();
    }

    if (filter.name == "sharp") {

        return std::make_unique<Sharpening>();
    }

    if (filter.name == "edge") {
        if (filter.parameters.size() != 1) {
            throw std::invalid_argument("EdgeDetection filter requires 1 parameter");
        }

        double threshold = std::stod(filter.parameters[0]);

        if (threshold < 0 || threshold > 1) {
            throw std::out_of_range("Threshold is out of range [0, 1]");
        }

        return std::make_unique<EdgeDetection>(threshold);
    }

    if (filter.name == "blur") {
        if (filter.parameters.size() != 1) {
            throw std::invalid_argument("GaussianBlur filter requires 1 parameter");
        }
        double sigma = std::stod(filter.parameters[0]);

        return std::make_unique<GaussianBlur>(sigma);
    }

    if (filter.name == "cryst") {
        if (filter.parameters.size() != 1) {
            throw std::invalid_argument("Crystallize filter requires 1 parameter");
        }
        double radius = std::stod(filter.parameters[0]);

        if (radius < 0) {
            throw std::invalid_argument("Radius must be positive");
        }

        return std::make_unique<Crystallize>(radius);
    }

    throw std::invalid_argument("Filter does not exist");
}
