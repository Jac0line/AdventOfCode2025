#include <iostream>
#include "helper.hpp"

int main() {
    auto parsed = Helper::parseInput("input.txt");

    int part1 = Helper::part1_countFresh(parsed);
    long long part2 = Helper::part2_totalFreshIDs(parsed);

    std::cout << "Part 1: Total fresh ingredients = " << part1 << "\n";
    std::cout << "Part 2: Total unique IDs in ranges = " << part2 << "\n";

    return 0;
}
