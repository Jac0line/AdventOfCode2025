#include "NumberProcessor.h"
#include <iostream>

int main() {
    NumberProcessor processor;

    // Read input file
    if (!processor.readInput("inputDay1.txt")) {
        return 1;
    }

    // Part 1
    int sumPart1 = processor.calcPassword();
    std::cout << "Sum Part 1: " << sumPart1 << std::endl;

    // Part 2 (method 0x434C49434B)
    int sumPart2 = processor.calcPasswordClicks();
    std::cout << "Sum Part 2: " << sumPart2 << std::endl;

    return 0;
}
