#ifndef JOLTAGESOLVER_HPP
#define JOLTAGESOLVER_HPP

#include <string>
#include <vector>

class JoltageSolver {
public:
    // Part 1: largest 2-digit number from each bank
    long long solvePart1(const std::vector<std::string>& banks);

    // Part 2: largest 12-digit number from each bank
    std::string solvePart2(const std::vector<std::string>& banks);

private:
    // Part 1 helper – brute force search for best 2 digits
    int maxTwoDigitJoltage(const std::string& s);

    // Part 2 helper – greedy largest subsequence of length k
    std::string maxSubsequenceDigits(const std::string& s, int k);

    // Convert string to __int128
    __int128 strToInt128(const std::string& s);

    // Convert __int128 to decimal string
    std::string int128ToString(__int128 x);
};

#endif
