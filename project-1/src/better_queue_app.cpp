#include <cstddef>
#include <iostream>
#include "better_queue.hpp"

using namespace cs251;

template <typename T>
void run_test();

template <typename T>
T parse_item(std::string itemstr);

int main() {
    try {
        std::string typestr;
        std::getline(std::cin, typestr);
        // std::cerr << typestr;
        if (typestr == "int") {
            run_test<int>();
        }
    } catch (const std::exception& e) {
        std::cerr << "Unhandled exception: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}

template <typename T>
void run_test() {
    BetterQueue<T> q;
    std::cout << std::endl;
    while (true) {
        std::string text{};
        std::getline(std::cin, text);
        std::string command;
        std::string valueStr = "0";
        size_t spacePos = text.find(' ');
        if (spacePos != std::string::npos) {
            command = text.substr(0, spacePos);   
            valueStr = text.substr(spacePos + 1); 
        } else {
            command = text;
        }
        const auto value = parse_item<T>(valueStr);
        try {
            if (command == "quit") {
                break;
            }
            if (command == "add") {
                std::cout << std::endl;
                q.add(value);
            } else if (command == "remove") {
                std::cout << q.remove() << std::endl;
            } else if (command == "peek") {
                std::cout << q.peek() << std::endl;
            } else if (command == "size") {
                std::cout << q.getSize() << std::endl;
            }
        } catch (const std::out_of_range& e) {
            std::cout << e.what() << std::endl;
        }
    }
}

template <>
int parse_item<int>(std::string itemstr) {
    return !itemstr.empty() ? std::atoi(itemstr.c_str()) : -2147483647 - 1;
}