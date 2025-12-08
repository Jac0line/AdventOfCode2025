#include "ForkliftHelper.hpp"

bool ForkliftHelper::inBounds(int r, int c, int R, int C) {
    return (r >= 0 && c >= 0 && r < R && c < C);
}

int ForkliftHelper::countNeighbors(const std::vector<std::string>& grid, int r, int c) {
    const int R = grid.size();
    const int C = grid[0].size();

    const int dr[8] = {-1,-1,-1, 0,0, 1,1,1};
    const int dc[8] = {-1, 0, 1,-1,1,-1,0,1};

    int neighbors = 0;

    for (int k = 0; k < 8; k++) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (inBounds(nr, nc, R, C) && grid[nr][nc] == '@')
            neighbors++;
    }
    return neighbors;
}

/* =====================
        PART 1
   ===================== */
int ForkliftHelper::countAccessibleRolls(const std::vector<std::string>& grid) {
    int R = grid.size();
    if (R == 0) return 0;
    int C = grid[0].size();

    int accessible = 0;

    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {

            if (grid[r][c] != '@')
                continue;

            int neighbors = countNeighbors(grid, r, c);
            if (neighbors < 4)
                accessible++;
        }
    }
    return accessible;
}

/* =====================
        PART 2
   ===================== */
long long ForkliftHelper::countRemovableRolls(std::vector<std::string> grid) {
    int R = grid.size();
    int C = grid[0].size();

    long long totalRemoved = 0;

    while (true) {
        std::vector<std::pair<int,int>> toRemove;

        // Find currently accessible rolls
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                if (grid[r][c] != '@') continue;
                if (countNeighbors(grid, r, c) < 4)
                    toRemove.emplace_back(r, c);
            }
        }

        if (toRemove.empty()) break;  // No more accessible rolls → stop

        // Remove all accessible rolls
        for (auto& p : toRemove) {
            grid[p.first][p.second] = '.'; // remove roll
        }

        totalRemoved += toRemove.size();
    }

    return totalRemoved;
}
