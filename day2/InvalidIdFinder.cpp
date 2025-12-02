#include "InvalidIdFinder.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool InvalidIdFinder::loadRanges(const std::string& fileName) {
    std::ifstream in(fileName);
    if (!in.is_open()) {
        std::cerr << "Error: unable to open input file\n";
        return false;
    }

    std::string line;
    std::getline(in, line);
    in.close();

    std::stringstream ss(line);
    std::string token;

    while (std::getline(ss, token, ',')) {
        if (!token.empty()) {
            ranges.push_back(parseRange(token));
        }
    }

    return true;
}

std::pair<long long, long long> InvalidIdFinder::parseRange(const std::string& token) const {
    size_t dash = token.find('-');
    long long start = std::stoll(token.substr(0, dash));
    long long end   = std::stoll(token.substr(dash + 1));
    return {start, end};
}

bool InvalidIdFinder::isRepeatedPattern(long long id) const {
    std::string s = std::to_string(id);
    int len = s.size();

    // Must consist of X repeated twice → even length only
    if (len % 2 != 0) return false;

    int half = len / 2;
    std::string left  = s.substr(0, half);
    std::string right = s.substr(half);

    return left == right;
}

long long InvalidIdFinder::sumInvalidIds() const {
    long long total = 0;

    for (auto& r : ranges) {
        long long start = r.first;
        long long end   = r.second;

        for (long long id = start; id <= end; ++id) {
            if (isRepeatedPattern(id)) {
                total += id;
            }
        }
    }

    return total;
}

bool InvalidIdFinder::isRepeatedPatternAtLeastTwice(long long id) const {
    std::string s = std::to_string(id);
    int len = s.size();

    // Try all possible pattern lengths
    // Minimum length of repeating pattern = 1
    // Maximum = len/2 (needs at least 2 repeats)
    for (int patLen = 1; patLen <= len / 2; ++patLen) {
        if (len % patLen != 0) continue; // must divide evenly

        int repeats = len / patLen;
        if (repeats < 2) continue; // must repeat at least twice

        std::string pattern = s.substr(0, patLen);

        bool ok = true;
        for (int r = 1; r < repeats; ++r) {
            if (s.substr(r * patLen, patLen) != pattern) {
                ok = false;
                break;
            }
        }

        if (ok) return true;
    }

    return false;
}

long long InvalidIdFinder::sumInvalidIdsPartTwo() const {
    long long total = 0;

    for (auto& r : ranges) {
        long long start = r.first;
        long long end   = r.second;

        for (long long id = start; id <= end; ++id) {
            if (isRepeatedPatternAtLeastTwice(id)) {
                total += id;
            }
        }
    }

    return total;
}
