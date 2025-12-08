#ifndef FORKLIFT_HELPER_HPP
#define FORKLIFT_HELPER_HPP

#include <vector>
#include <string>

class ForkliftHelper {
public:
    // Part 1
    int countAccessibleRolls(const std::vector<std::string>& grid);

    // Part 2
    long long countRemovableRolls(std::vector<std::string> grid);

private:
    bool inBounds(int r, int c, int R, int C);
    int countNeighbors(const std::vector<std::string>& grid, int r, int c);
};

#endif
