#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

#include "union_find.hpp"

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
    UnionFind<T> uf;
    std::string line;

    std::cout << std::fixed << std::setprecision(1);

    // Process commands from standard input
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string command;
        ss >> command;

        if (command == "quit") break;

        try {
            if (command == "init") {
                size_t size;
                ss >> size;
                std::vector<T> dummy_data(size, parse_item<T>("1"));  // All elements initialized with value 1 (Used in Part 3)
                uf.initialize(size, dummy_data);
                std::cout << "Initialized with " << size << " elements.\n";
            }
            else if (command == "find") {
                size_t id;
                ss >> id;
                std::cout << "Root of " << id << " is " << uf.find(id) << '\n';
            }
            else if (command == "union") {
                size_t a, b;
                ss >> a >> b;
                uf.union_region(a, b);
                std::cout << "Unioned " << a << " and " << b << '\n';
            }
            else if (command == "mean") {
                size_t id;
                ss >> id;
                std::cout << "Mean of region containing " << id << " is " << uf.get_mean(id) << '\n';
            }
            else if (command == "regions") {
                std::cout << "Region count: " << uf.get_region_count() << '\n';
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';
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