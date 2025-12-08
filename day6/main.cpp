#include "helper.hpp"
#include <iostream>
#include <vector>
#include <string>

int main()
{
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line))
    {
        lines.push_back(line);
    }

    auto problems = parseWorksheet(lines);
    long long total = 0;

    for (const auto &p : problems)
    {
        total += evaluateProblem(p);
    }

    std::cout << total << std::endl;

    auto problemspt2 = parseWorksheetPart2(lines);
    long long totalpt2 = 0;

    for (const auto &p : problemspt2)
    {
        totalpt2 += evaluateProblem(p);
    }

    std::cout << totalpt2 << std::endl;

    return 0;
}