#include "helper.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

Helper::ParsedData Helper::parseInput(const std::string& filename) {
    ParsedData data;
    std::ifstream file(filename);

    if (!file) {
        std::cerr << "ERROR: Cannot open file: " << filename << "\n";
        return data;
    }

    std::string line;
    bool readingRanges = true;

    while (std::getline(file, line)) {
        if (line.empty()) {
            readingRanges = false;
            continue;
        }

        if (readingRanges) {
            long long a, b;
            char dash;
            std::stringstream ss(line);
            ss >> a >> dash >> b;
            data.ranges.emplace_back(a, b);
        } else {
            long long v = std::stoll(line);
            data.values.push_back(v);
        }
    }

    return data;
}

static bool isFresh(long long v, const std::vector<std::pair<long long, long long>>& ranges) {
    for (const auto& r : ranges) {
        if (v >= r.first && v <= r.second)
            return true;
    }
    return false;
}

int Helper::part1_countFresh(const ParsedData& data) {
    int count = 0;
    for (long long v : data.values) {
        if (isFresh(v, data.ranges))
            count++;
    }
    return count;
}

long long Helper::part2_totalFreshIDs(const ParsedData& data) {
    if (data.ranges.empty()) return 0;

    // Copy ranges and sort by start
    std::vector<std::pair<long long, long long>> merged = data.ranges;

    std::sort(merged.begin(), merged.end());

    // Merge overlapping
    std::vector<std::pair<long long, long long>> compact;
    compact.push_back(merged[0]);

    for (size_t i = 1; i < merged.size(); i++) {
        auto& last = compact.back();
        auto& cur = merged[i];

        if (cur.first <= last.second + 1) {
            // Overlaps or touches → merge
            last.second = std::max(last.second, cur.second);
        } else {
            compact.push_back(cur);
        }
    }

    // Count total span
    long long total = 0;
    for (auto& r : compact) {
        total += (r.second - r.first + 1);
    }

    return total;
}
