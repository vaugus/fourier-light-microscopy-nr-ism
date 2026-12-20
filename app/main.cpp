#include <iostream>

#include "ftiqa/image_util.hpp"
#include "ftiqa/sample_function.hpp"
#include "ftiqa/configuration.hpp"
#include "ftiqa/validation.hpp"

int main(int argc, char **argv) {
    if (argc != 3 && argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <input_file_path> <output_path> [descriptor_file_name.csv]" << std::endl;
        std::cerr << "If descriptor_file_name.csv is omitted, the input file name is used with a .csv extension." << std::endl;
        return EXIT_FAILURE;
    }

    const std::string datasetPath = argv[1];
    const std::string outputPath = argv[2];
    const std::string outputFilename = argc == 4 ? argv[3] : "";
    
    try {
        validation::validateInput(datasetPath);
        validation::validateOutput(outputPath);
        if (!outputFilename.empty()) {
            validation::validateStringArgument(outputFilename, "Output Filename");
        }

        Configuration::instance().load();

        std::unique_ptr<SampleFunction> sampleProcessor =
            std::make_unique<SampleFunction>(datasetPath, outputPath, outputFilename);
        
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
