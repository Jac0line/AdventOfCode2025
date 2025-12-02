#include <iostream>
#include "InvalidIdFinder.h"

int main() {
    InvalidIdFinder finder;

    if (!finder.loadRanges("input.txt")) {
        return 1;
    }

    long long part1 = finder.sumInvalidIds();
    std::cout << "Part 1 sum of invalid IDs: " << part1 << std::endl;

    long long part2 = finder.sumInvalidIdsPartTwo();
    std::cout << "Part 2 sum of invalid IDs: " << part2 << std::endl;

    return 0;
}
