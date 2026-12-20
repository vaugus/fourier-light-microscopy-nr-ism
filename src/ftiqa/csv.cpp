/**
 * @file csv.cpp
 *
 * @brief Source file for the implementation of the
 * CSVWriter class.
 *
 * Implementation of CSVWriter class
 * with methods to write data into csv files.
 *
 * @author Victor Augusto 
 * @version 1.0
 * @date 2019-11-21
 */

#include "ftiqa/csv.hpp"

#include <numeric>


CSVWriter::CSVWriter() {}

CSVWriter::~CSVWriter() {}

/**
 * Accepts a range and appends all the elements in the range
 * to the last row, seperated by delimeter (default is comma).
 */
void CSVWriter::writeSingleFFTCoeffCsv(std::vector<double> const &data) {
	// Adding header to CSV File
	const std::vector<std::string> header = {"grayscale"};
	addDataInRow(header.begin(), header.end());

	std::vector<double> tmp;
	for (unsigned i = 0; i < data.size(); i++) {
		tmp = {data[i]};

		addDataInRow(tmp.begin(), tmp.end());
		tmp.clear();
	}
}

bool CSVWriter::createParentDirectory(const std::string& outputPath) {
	const std::filesystem::path parentDirectory =
		std::filesystem::path(outputPath).parent_path();

	// An output filename in the current directory has no parent to create.
	if (parentDirectory.empty()) {
		return true;
	}

	std::error_code errorCode;
	std::filesystem::create_directories(parentDirectory, errorCode);
	if (errorCode) {
		const std::string message = "Failed to create parent directory '" +
			parentDirectory.string() + "': " + errorCode.message();
		std::cerr << message << std::endl;
		throw std::runtime_error(message);
	}

	// create_directories returns false when the directory already exists;
	// make sure the existing path is actually a directory.
	if (!std::filesystem::is_directory(parentDirectory, errorCode) || errorCode) {
		const std::string message = "CSV parent path is not a directory: '" +
			parentDirectory.string() + "'";
		std::cerr << message << std::endl;
		throw std::runtime_error(message);
	}

	return true;
}

bool CSVWriter::createTemporaryCSV(const std::string& outputPath) {
	createParentDirectory(outputPath);
	const std::filesystem::path temporaryPath = std::filesystem::path(outputPath).string() + ".tmp";
	std::ofstream file(temporaryPath, std::ios::out | std::ios::trunc);
	if (!file) {
		throw std::runtime_error("Failed to create temporary CSV file: '" + temporaryPath.string() + "'");
	}
	file.close();
	if (file.fail()) {
		throw std::runtime_error("Failed to close temporary CSV file: '" + temporaryPath.string() + "'");
	}
	setFilename(temporaryPath.string());
	return true;
}

void CSVWriter::removeTemporaryDescriptor(const std::string& outputPath) {
	const std::filesystem::path temporaryPath = std::filesystem::path(outputPath).string() + ".tmp";
	std::error_code errorCode;
	std::filesystem::remove(temporaryPath, errorCode);
	if (errorCode) {
		throw std::runtime_error("Failed to remove temporary CSV file '" + temporaryPath.string() + "': " + errorCode.message());
	}
}

void CSVWriter::renameTemporaryDescriptor(const std::string& outputPath) {
	const std::filesystem::path temporaryPath = std::filesystem::path(outputPath).string() + ".tmp";
	std::error_code errorCode;
	std::filesystem::rename(temporaryPath, outputPath, errorCode);
	if (errorCode) {
		throw std::runtime_error("Failed to rename temporary CSV file to '" + outputPath + "': " + errorCode.message());
	}
}


/**
 * Accepts a range and appends all the elements in the range
 * to the last row, seperated by delimeter (default is comma).
 */
void CSVWriter::writeFFTDescriptorDataset(std::vector<std::vector<double>> const &data) {
	if (data.empty()) {
		throw std::invalid_argument("Cannot write an empty CSV descriptor dataset.");
	}
	// Adding header to CSV File
	std::vector<int> header(data[0].size());
    std::iota(header.begin(), header.end(), 0);

	addDataInRow(header.begin(), header.end());

	for (auto const& elem : data) {
		addDataInRow(elem.begin(), elem.end());
	}
}


/*******************************************************************
 *******************************************************************
 * Getter and Setter methods.
 *******************************************************************
 *******************************************************************
 */
void CSVWriter::setFilename(std::string const& filename) {
	this->filename = filename;
}

std::string CSVWriter::getFilename() {
	return this->filename;
}

void CSVWriter::setDelimiter(std::string const& delimiter) {
	this->delimiter = delimiter;
}

std::string CSVWriter::getDelimiter() {
	return this->delimiter;
}

void CSVWriter::setLineCount(unsigned const& linecount) {
	this->linecount = linecount;
}

unsigned CSVWriter::getLineCount() {
	return this->linecount;
}
