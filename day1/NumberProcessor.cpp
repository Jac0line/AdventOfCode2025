#include "NumberProcessor.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cmath>

std::pair<char, int> NumberProcessor::parseLine(const std::string& line) {
    std::string dir = line.substr(0,1);
    char direction = dir[0];
    int nr = std::stoi(line.substr(1));
    return {direction, nr};
}

bool NumberProcessor::readInput(const std::string& fileName) {
    std::ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Unable to open file!" << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(inputFile, line)) {
        auto [direction, nr] = parseLine(line);
        directions.push_back(direction);
        numbers.push_back(nr);
    }
    inputFile.close();
    return true;
}

int NumberProcessor::calcPassword() const {
    int pos = 50;           // starting position
    int zeroCount = 0;

    // directions and numbers are member vectors
    size_t n = directions.size();
    for (size_t i = 0; i < n && i < numbers.size(); ++i) {
        char dir = directions[i];
        int steps = numbers[i];

        if (dir == 'L') {
            pos = (pos - (steps % 100) + 100) % 100;
        } else { // assume 'R'
            pos = (pos + (steps % 100)) % 100;
        }

        if (pos == 0) ++zeroCount;
    }
    return zeroCount;
}

int NumberProcessor::calcPasswordClicks() const {
    int pos = 50;
    int zeroCount = 0;

    size_t n = directions.size();
    for (size_t i = 0; i < n; ++i) {
        char dir = directions[i];
        int steps = numbers[i];

        // Handle each individual click
        for (int s = 0; s < steps; ++s) {
            if (dir == 'L') {
                pos--;
                if (pos < 0) pos = 99;
            } else { // 'R'
                pos++;
                if (pos > 99) pos = 0;
            }

            if (pos == 0)
                zeroCount++;
        }
    }

    return zeroCount;
}
