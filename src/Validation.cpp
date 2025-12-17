#include "Validation.h"
#include <iostream>
#include <limits>

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> x)) {
            std::cout << "Invalid input. Please enter an integer.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (x < minVal || x > maxVal) {
            std::cout << "Out of range. Enter a value between " << minVal << " and " << maxVal << ".\n";
            continue;
        }
        return x;
    }
}

std::string readNonEmptyLine(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty()) return s;
        std::cout << "Input cannot be empty.\n";
    }
}
