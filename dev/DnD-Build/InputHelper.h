#pragma once
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

namespace InputHelper {


    inline int getValidatedInt(const std::string& prompt, int minVal, int maxVal) {
        std::string line;
        while (true) {
            std::cout << prompt;
            if (!std::getline(std::cin, line)) {
                std::cout << "\nInput stream closed. Exiting.\n";
                std::exit(0);
            }

            size_t start = line.find_first_not_of(" \t\r\n");
            if (start == std::string::npos) {
                std::cout << "Input cannot be empty. Please enter a number from "
                    << minVal << " to " << maxVal << ".\n";
                continue;
            }
            size_t end = line.find_last_not_of(" \t\r\n");
            std::string trimmed = line.substr(start, end - start + 1);

            std::istringstream iss(trimmed);
            int value = 0;
            char extra = '\0';
            if ((iss >> value) && !(iss >> extra) && value >= minVal && value <= maxVal) {
                return value;
            }

            std::cout << "Invalid input. Please enter a whole number from "
                << minVal << " to " << maxVal << ".\n";
        }
    }

    inline bool getValidatedYesNo(const std::string& prompt) {
        std::string line;
        while (true) {
            std::cout << prompt;
            if (!std::getline(std::cin, line)) {
                std::cout << "\nInput stream closed. Exiting.\n";
                std::exit(0);
            }

            std::string cleaned;
            for (unsigned char ch : line) {
                if (!std::isspace(ch)) {
                    cleaned.push_back(static_cast<char>(std::tolower(ch)));
                }
            }

            if (cleaned == "y" || cleaned == "yes") return true;
            if (cleaned == "n" || cleaned == "no")  return false;

            std::cout << "Invalid input. Please enter 'y' (yes) or 'n' (no).\n";
        }
    }

    inline std::string getValidatedString(const std::string& prompt, bool allowEmpty = false) {
        std::string line;
        while (true) {
            std::cout << prompt;
            if (!std::getline(std::cin, line)) {
                std::cout << "\nInput stream closed. Exiting.\n";
                std::exit(0);
            }

            size_t start = line.find_first_not_of(" \t\r\n");
            if (start == std::string::npos) {
                if (allowEmpty) return "";
                std::cout << "Input cannot be blank. Please try again.\n";
                continue;
            }

            size_t end = line.find_last_not_of(" \t\r\n");
            return line.substr(start, end - start + 1);
        }
    }
}
