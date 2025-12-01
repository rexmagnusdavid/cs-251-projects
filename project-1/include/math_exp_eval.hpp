#pragma once

#include "better_stack.hpp"
#include <vector>
#include <fstream>
#include <cmath>
#include <iostream>

namespace cs251 {

class MathExpressionEvaluator {
    public:
        class EvaluatorResult {
            public:
                long long key;

                EvaluatorResult(long long k) : key(k) {}

                bool operator==(const EvaluatorResult& other) const {
                    return this->key == other.key;
                }
        };

        static std::vector<EvaluatorResult> getExpressionResults(const std::string& filename);
    
    private:
        static bool isOperator(const std::string &character);
        static int getPrecedence(const std::string& op);
        static long long customPower(long long base, long long power);
};

inline bool MathExpressionEvaluator::isOperator(const std::string& character) {
    return character == "+" || character == "-" || character == "*" || character == "/" || character == "^";
}

inline int MathExpressionEvaluator::getPrecedence(const std::string& op) {
    if (op == "^") {
        return 3;
    }

    if (op == "*") {
        return 2;
    }

    if (op == "/") {
        return 2;
    }

    if (op == "+") {
        return 1;
    }

    if (op == "-") {
        return 1;
    }

    return 0;
}

inline long long MathExpressionEvaluator::customPower(long long base, long long power) {
    long long res = 1;

    if (base == 0) {
        return 0;
    }

    while (power > 0) {
        if (power % 2 == 1) {
            res *= base;
        }

        base *= base;
        power /= 2;
    }

    return res;
}

inline std::vector<MathExpressionEvaluator::EvaluatorResult> MathExpressionEvaluator::getExpressionResults(const std::string& filename) {
    std::ifstream input(filename);
    std::vector<EvaluatorResult> output;
    if (!input.is_open()) {
        return output;
    }

    int numOfLines;
    input >> numOfLines;
    std::string line;
    std::getline(input, line);

    for (int i = 0; i < numOfLines; i++) {
        std::getline(input, line);
        std::vector<std::string> characters;
        bool expect_operand = true;
        for (size_t j = 0; j < line.length(); j++) {
            if (isspace(line[j])) {
                continue;
            }

            if (isdigit(line[j])) {
                std::string number;
                while (j < line.length() && isdigit(line[j])) {
                    number += line[j];
                    j++;
                }
                j--;

                characters.push_back(number);
                expect_operand = false;
                continue;
            }
            
            if (line[j] == '-' && expect_operand) {
                j++;
                std::string number = "-";
                while (j < line.length() && isdigit(line[j])) {
                    number += line[j];
                    j++;
                }
                j--;

                characters.push_back(number);
                expect_operand = false;
                continue;
            }
            
            if (line[j] == '(') {
                characters.push_back("(");
                expect_operand = true;
                continue;
            }
            
            if (line[j] == ')') {
                characters.push_back(")");
                expect_operand = false;
                continue;
            }

            characters.push_back(std::string(1, line[j]));
            expect_operand = true;
        }
        
        std::vector<std::string> postfix;
        BetterStack<std::string> operators;
        for (const auto& character : characters) {
            if (isdigit(character[0]) || (character[0] == '-' && character.length() > 1)) {
                postfix.push_back(character);
                continue;
            }
            
            if (isOperator(character)) {
                while (!operators.isEmpty() && operators.peek() != "(" &&
                       ((getPrecedence(operators.peek()) > getPrecedence(character)) ||
                        (getPrecedence(operators.peek()) == getPrecedence(character) && character != "^"))) {
                    postfix.push_back(operators.pop());
                }
                operators.push(character);
                continue;
            }
            
            if (character == "(") {
                operators.push(character);
                continue;
            }
            
            if (character == ")") {
                while (!operators.isEmpty() && operators.peek() != "(") {
                    postfix.push_back(operators.pop());
                }
                if (!operators.isEmpty()) operators.pop();
                continue;
            }
        }

        while (!operators.isEmpty()) {
            postfix.push_back(operators.pop());
        }

        BetterStack<long long> result;
        for (const auto& character : postfix) {
            if (isdigit(character[0]) || (character[0] == '-' && character.length() > 1)) {
                result.push(std::stoll(character));
                continue;
            }

            long long val2 = result.pop();
            long long val1 = result.pop();
            switch (character[0]) {
                case '+': {
                    result.push(val1 + val2);
                    break;
                }

                case '-': {
                    result.push(val1 - val2);
                    break;
                }

                case '*': {
                    result.push(val1 * val2);
                    break;
                }

                case '/': {
                    long long division = val1 / val2;
                    if ((val1 % val2 != 0) && ((val1 < 0) != (val2 < 0))) {
                        division--;
                    }
                    result.push(division);
                    break;
                }

                case '^': {
                    result.push(customPower(val1, val2));
                    break;
                }
            }
        }

        if (!result.isEmpty()) {
            output.emplace_back(result.pop());
        }
    }
    
    return output;
}

} // namespace cs251