#ifndef INPUTDATA_H
#define INPUTDATA_H
#include<iostream>
#include<limits>
template <typename T>
T getInput(const std::string& prompt) {
    T input;
    while (true) {
        std::cout << prompt;
        std::cin >> input;

        // Check if input is valid
        if (std::cin.fail()) {
            // Clear the error flag
            std::cin.clear();
            // Ignore the invalid input in the buffer
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a valid value.\n";
        } else {
            // If input is valid, break out of the loop
            break;
        }
    }
    return input;
}
#endif