#include <iostream>
#include <vector>
#include "math_exp_eval.hpp"

using namespace cs251;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];

    try {
        std::vector<MathExpressionEvaluator::EvaluatorResult> results;
        results = MathExpressionEvaluator().getExpressionResults(filename);

        for (const auto& result : results) {
            std::cout << result.key << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}