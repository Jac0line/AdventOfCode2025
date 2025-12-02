#ifndef INVALIDIDFINDER_H
#define INVALIDIDFINDER_H

#include <string>
#include <vector>

class InvalidIdFinder {
public:
    bool loadRanges(const std::string& fileName);
    long long sumInvalidIds() const;
    long long sumInvalidIdsPartTwo() const;

private:
    std::vector<std::pair<long long, long long>> ranges;
    bool isRepeatedPattern(long long id) const;
    bool isRepeatedPatternAtLeastTwice(long long id) const;
    std::pair<long long, long long> parseRange(const std::string& token) const;
};

#endif // INVALIDIDFINDER_H
