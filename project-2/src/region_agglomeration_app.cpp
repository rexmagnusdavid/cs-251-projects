
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

#include "region_agglomeration.hpp"

using namespace cs251;

// Template declaration for running tests with a specific type
template <typename T>
void run_test();

// Converts string input into appropriate type
template <typename T>
T parse_item(std::string itemstr);

int main() {
    try {
        std::string typestr;
        std::getline(std::cin, typestr);

        // Dispatch to correct test runner based on input type
        if (typestr == "int") {
            run_test<int>();
        } else if (typestr == "float") {
            run_test<float>();
        }
    } catch (const std::exception& e) {
        std::cerr << "Unhandled exception: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}

template <typename T> 
void run_test() {
    std::string line;
    size_t width = 0, height = 0;

    std::cout << std::fixed << std::setprecision(1);

    // Step 1: Read dimensions
    std::getline(std::cin, line);
    std::stringstream dimss(line);
    dimss >> width >> height;

    if (width == 0 || height == 0) {
        throw std::runtime_error("Invalid dimensions.");
    }

    // Step 2: Read image
    std::getline(std::cin, line);
    std::stringstream imgss(line);
    std::vector<T> grayscale_image;
    std::string pixel;
    while (imgss >> pixel) {
        grayscale_image.push_back(parse_item<T>(pixel));
    }

    if (grayscale_image.size() != width * height) {
        throw std::runtime_error("Incorrect number of pixels for given dimensions.");
    }

    // Step 3: Create RegionAgglomerator
    RegionAgglomerator<T> agglomerator(grayscale_image, width, height);

    // Step 4: Command loop
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string command;
        ss >> command;

        if (command == "quit") {
            break;
        } else if (command == "segment") {
            double threshold;
            ss >> threshold;
            agglomerator.segment(static_cast<T>(threshold));

            // Generates Visualizations
            agglomerator.write_original_image();
            agglomerator.write_region_mean_image();  

        } else if (command == "map") {
            agglomerator.print_region_map();
        } else if (command == "regions") {
            std::cout << "Total regions: " << agglomerator.get_region_count() << '\n';
        } else if (command == "clear") {
            agglomerator.clear();
            std::cout << "Class reset for next segment" << "\n\n";
        } else {
            std::cout << "Unknown command: " << command << '\n';
        }
    }
}

// Specialization to convert string to int
template <>
int parse_item<int>(std::string itemstr) {
    return !itemstr.empty() ? std::atoi(itemstr.c_str()) : 0;
}

// Specialization to convert string to float
template <>
float parse_item<float>(std::string itemstr) {
    return !itemstr.empty() ? std::atof(itemstr.c_str()) : 0.0f;
}