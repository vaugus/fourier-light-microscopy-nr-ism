#include <iostream>
#include <memory>
#include <stdexcept>

#include "ftiqa/image_util.hpp"
#include "ftiqa/sample_function.hpp"
#include "ftiqa/configuration.hpp"

void validateStringArgument(const std::string& value, const std::string& argument_name) {
    if (value.empty()) {
        throw std::invalid_argument(argument_name + " must not be empty.");
    }
}

int main(int argc, char **argv) {
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <input_image_path> <output_path>" << std::endl;
        return EXIT_FAILURE;
    }

    const std::string datasetPath = argv[1];
    const std::string outputPath = argv[2];
    
    try {
        validateStringArgument(datasetPath, "Dataset path");
        validateStringArgument(outputPath, "Output path");

        Configuration::instance().load();

        std::unique_ptr<SampleFunction> sampleProcessor = std::make_unique<SampleFunction>();
        
        std::vector<cv::Mat> images = imageutil::loadDataset(datasetPath);

        sampleProcessor->runBatchFFT(images);
        images.clear();
    } catch (const std::exception& e) {
        std::cerr << "An exception occurred during execution: " << e.what() << std::endl;
        return EXIT_FAILURE;
    } catch (...) {
        std::cerr << "An unknown error occurred." << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
