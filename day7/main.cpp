#include <iostream>
#include "helper.hpp"

int main() {
    std::string filename = "input.txt";

    long long result = part1(filename);
    std::cout << "Total splits: " << result << "\n";

    long long result2 = part2(filename);
    std::cout << "Total timelines: " << result2 << "\n";

    return 0;
}
