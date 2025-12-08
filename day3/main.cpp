#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "JoltageSolver.hpp"

int main() {
    std::ifstream fin("input.txt");
    if (!fin) {
        std::cerr << "Error opening input.txt\n";
        return 1;
    }

    std::vector<std::string> banks;
    std::string line;

    while (std::getline(fin, line)) {
        std::string s;
        for (char c : line)
            if (!std::isspace((unsigned char)c))
                s.push_back(c);

        if (!s.empty())
            banks.push_back(s);
    }

    JoltageSolver solver;

    // Part 1
    long long part1 = solver.solvePart1(banks);
    std::cout << "Part 1 total joltage: " << part1 << "\n";

    // Part 2
    std::string part2 = solver.solvePart2(banks);
    std::cout << "Part 2 total joltage: " << part2 << "\n";

    return 0;
}
