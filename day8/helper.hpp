#ifndef HELPER_HPP
#define HELPER_HPP

#include <vector>
#include <array>
#include <string>

using Point = std::array<long long,3>;

struct Edge {
    int u, v;
    unsigned long long dist2;
};

class UnionFind {
public:
    UnionFind(int n);
    int find(int x);
    bool unite(int a, int b);
    int size(int x) const;
    int count_sets() const;
private:
    std::vector<int> parent;
    std::vector<int> sz;
};

std::vector<Point> read_points_from_file(const std::string &filename);
std::vector<Edge> build_k_closest_edges(const std::vector<Point> &pts, int K);
std::vector<Edge> build_all_edges(const std::vector<Point> &pts); // added for Part2

#endif // HELPER_HPP
