#include "ftiqa/sample_function.hpp"

#include <algorithm>
#include <ctime>
#include <filesystem>

#include "ftiqa/csv.hpp"
#include "ftiqa/statistical_analysis.hpp"

using namespace std;

/**
 * Implementation of the SampleFunction class.
 *
 * @author Victor Augusto
 * @version 1.0
 */


/**
 * Parametrizes a batch FFT approach execution.
 *
 * @param images    The image to suffer the analysis.
 * @param params    The image to suffer the analysis.
 */
void SampleFunction::runBatchFFT(std::vector<cv::Mat> &images) {
    // Generate the radial vectors for all spectra
    const unsigned n = getFinalSpectrumSize(images[0]);
    SampleFunctionBase::generateRadialVectors(n);

    StatisticalAnalysis *analysis = new StatisticalAnalysis();

    cv::Mat graySpectrum;
    std::vector<std::vector<double>> coefficients;
    std::vector<double> tmp;

    std::vector<cv::Mat>::iterator it;
    for (it = std::begin(images); it != std::end(images); ++it) {
        // perform the fast fourier transform
        SampleFunctionBase::fft(*it, graySpectrum);

        // extract the coefficient vector
        tmp = SampleFunctionBase::computeSampleFunction(graySpectrum);

        coefficients.emplace_back(tmp);

        graySpectrum.release();
        tmp.clear();
    }

    std::vector<std::vector<double>> data;
    std::vector<std::vector<double>> kurtosisArray;

    analysis->computeKurtosisAllCropSizes(coefficients, data, kurtosisArray);
    
    const unsigned crop = analysis->findMaximumRange(kurtosisArray);
    
    std::vector<double> iqr = analysis->computeDatasetIqr(data, crop);

    for (unsigned i = 0; i < iqr.size(); ++i) {
        std::cout << "IQR for image " << i << ": " << iqr[i] << std::endl;
    }
    
    CSVWriter *writer = new CSVWriter();
    const std::filesystem::path csvPath = std::filesystem::path(getOutputPath()) / getOutputFilename();

    try {
        writer->setDelimiter(",");
        writer->setLineCount(0);
        writer->createTemporaryCSV(csvPath.string());
        writer->writeFFTDescriptorDataset(coefficients);
        writer->renameTemporaryDescriptor(csvPath.string());
    } catch(const std::exception& e) {
        std::cerr << "An exception occurred during execution: " << e.what() << std::endl;
        try {
            writer->removeTemporaryDescriptor(csvPath.string());
        } catch (const std::exception& cleanupError) {
            std::cerr << "Failed to remove temporary CSV file: " << cleanupError.what() << std::endl;
        }
    }

    images.clear();
    delete writer;
}


void SampleFunction::sortEnergyDistances(std::vector<std::pair<int, double>> &arr) {

    auto comparator = [&](std::pair<int, double> a, std::pair<int, double> b)-> bool {
        return a.second > b.second;
    };

    // sort the maps according to the mean 
    sort(arr.begin(), arr.end(), comparator);
}

unsigned SampleFunction::getFinalSpectrumSize(cv::Mat const &img) {
    return std::max(img.rows, img.cols) / 2;
}
