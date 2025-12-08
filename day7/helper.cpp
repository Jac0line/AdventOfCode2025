#include "helper.hpp"
#include <vector>
#include <string>
#include <fstream>
#include <queue>
#include <set>
#include <iostream>

struct Beam {
    int r;
    int c;
};

long long part1(const std::string& filename) {
    std::ifstream file(filename);
    if(!file.is_open()) {
        std::cerr << "Error opening file\n";
        return -1;
    }

    std::vector<std::string> grid;
    std::string line;

    while(std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        grid.push_back(line);
    }
    file.close();

    int R = grid.size();
    int C = grid[0].size();

    // find S
    int startC = -1;
    for (int c = 0; c < C; c++) {
        if (grid[0][c] == 'S') {
            startC = c;
            break;
        }
    }

    if (startC == -1) {
        std::cerr << "No S found.\n";
        return -1;
    }

    std::queue<Beam> q;
    q.push({0, startC});

    long long splitCount = 0;

    // avoid infinite loops
    std::set<std::pair<int,int>> visited;

    // track splitter activations
    std::set<std::pair<int,int>> activatedSplitters;

    while (!q.empty()) {
        Beam b = q.front();
        q.pop();

        int r = b.r;
        int c = b.c;

        if (visited.count({r, c})) continue;
        visited.insert({r, c});

        while (true) {
            r++;
            if (r >= R) break; // exits manifold

            char cell = grid[r][c];

            if (cell == '^') {
                // only count if not yet activated
                if (!activatedSplitters.count({r, c})) {
                    splitCount++;
                    activatedSplitters.insert({r, c});
                }

                // left beam
                if (c - 1 >= 0)
                    q.push({r, c - 1});

                // right beam
                if (c + 1 < C)
                    q.push({r, c + 1});

                break; // stop this beam at splitter
            }

            // otherwise '.', continue down
        }
    }

    return splitCount;
}

long long dfs(int r, int c,
              const std::vector<std::string>& grid,
              std::vector<std::vector<long long>>& memo)
{
    int R = grid.size();
    int C = grid[0].size();

    // Out of bounds → this timeline exits the manifold.
    if (r >= R || c < 0 || c >= C)
        return 1;

    // Memoized result
    if (memo[r][c] != -1)
        return memo[r][c];

    // Move downward
    int nr = r + 1;
    int nc = c;

    char cell = (nr < R ? grid[nr][nc] : '.');

    if (nr >= R) {
        // exiting bottom
        return memo[r][c] = 1;
    }

    if (cell == '^') {
        // Split: one branch left, one branch right
        long long left = dfs(nr, nc - 1, grid, memo);
        long long right = dfs(nr, nc + 1, grid, memo);
        return memo[r][c] = left + right;
    }

    // Free space → continue straight down
    return memo[r][c] = dfs(nr, nc, grid, memo);
}

long long part2(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file\n";
        return -1;
    }

    std::vector<std::string> grid;
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        grid.push_back(line);
    }
    file.close();

    int R = grid.size();
    int C = grid[0].size();

    // Locate S
    int startC = -1;
    for (int c = 0; c < C; c++) {
        if (grid[0][c] == 'S') {
            startC = c;
            break;
        }
    }

    if (startC == -1) {
        std::cerr << "No S found\n";
        return -1;
    }

    // Memoization table, initialized with -1
    std::vector<std::vector<long long>> memo(R, std::vector<long long>(C, -1));

    // DFS from (0, startC)
    return dfs(0, startC, grid, memo);
}
