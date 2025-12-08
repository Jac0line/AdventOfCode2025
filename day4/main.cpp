#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "ForkliftHelper.hpp"

int main() {
    std::ifstream fin("input.txt");
    if (!fin) {
        std::cerr << "Error: Could not open input.txt\n";
        return 1;
    }

    std::vector<std::string> grid;
    std::string line;

    while (std::getline(fin, line)) {
        if (!line.empty())
            grid.push_back(line);
    }

    ForkliftHelper helper;

    int part1 = helper.countAccessibleRolls(grid);
    long long part2 = helper.countRemovableRolls(grid);

    std::cout << "Part 1: Accessible paper rolls = " << part1 << "\n";
    std::cout << "Part 2: Total removable rolls = " << part2 << "\n";

    return 0;
}
