#pragma once
#include <string>
#include <vector>

struct Problem
{
    std::vector<long long> nums;
    char op; // '+' or '*'
};

std::vector<Problem> parseWorksheet(const std::vector<std::string> &lines);
std::vector<Problem> parseWorksheetPart2(const std::vector<std::string> &lines);
long long evaluateProblem(const Problem &p);