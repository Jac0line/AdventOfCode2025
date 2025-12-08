#pragma once
#include <vector>
#include <string>

class Helper {
public:
    struct ParsedData {
        std::vector<std::pair<long long, long long>> ranges;  
        std::vector<long long> values;
    };

    static ParsedData parseInput(const std::string& filename);

    static int part1_countFresh(const ParsedData& data);
    static long long part2_totalFreshIDs(const ParsedData& data);
};
