#ifndef NUMBERPROCESSOR_H
#define NUMBERPROCESSOR_H

#include <vector>
#include <string>

class NumberProcessor {
private:
    std::vector<char> directions;
    std::vector<int> numbers;
    std::pair<char, int> parseLine(const std::string& line);
public:
    bool readInput(const std::string& fileName);
    int calcPassword() const;
    int calcPasswordClicks() const;
};

#endif // NUMBERPROCESSOR_H
