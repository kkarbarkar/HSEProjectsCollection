#include "handlers/img_processor_controller.h"

#include <iostream>

int main(int argc, char* argv[]) {
    try {
        ImageProcessorController controller;
        controller.Process(argc, argv);
    } catch (const std::exception& exception) {
        std::cerr << "Catch error: " << exception.what() << std::endl;

        return 1;
    }

    return 0;
}