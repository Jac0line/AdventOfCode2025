#include "helper.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <queue>

UnionFind::UnionFind(int n) : parent(n), sz(n,1) {
    for (int i = 0; i < n; ++i) parent[i] = i;
}

int UnionFind::find(int x) {
    if (parent[x] == x) return x;
    return parent[x] = find(parent[x]);
}

bool UnionFind::unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    if (sz[a] < sz[b]) std::swap(a,b);
    parent[b] = a;
    sz[a] += sz[b];
    return true;
}

int UnionFind::size(int x) const {
    int r = x;
    while (parent[r] != r) r = parent[r];
    return sz[r];
}

int UnionFind::count_sets() const {
    int n = parent.size();
    int c = 0;
    for (int i = 0; i < n; ++i) if (parent[i] == i) ++c;
    return c;
}

std::vector<Point> read_points_from_file(const std::string &filename) {
    std::ifstream ifs(filename);
    if (!ifs) throw std::runtime_error("Could not open file: " + filename);
    std::vector<Point> pts;
    std::string line;
    while (std::getline(ifs, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string token;
        Point p{};
        int idx = 0;
        while (std::getline(ss, token, ',')) {
            if (idx >= 3) break;
            p[idx++] = std::stoll(token);
        }
        if (idx != 3) throw std::runtime_error("Bad line in input: " + line);
        pts.push_back(p);
    }
    return pts;
}

static inline unsigned long long dist2(const Point &a, const Point &b) {
    long long dx = a[0] - b[0];
    long long dy = a[1] - b[1];
    long long dz = a[2] - b[2];
    unsigned long long ux = (unsigned long long)(dx < 0 ? -dx : dx);
    unsigned long long uy = (unsigned long long)(dy < 0 ? -dy : dy);
    unsigned long long uz = (unsigned long long)(dz < 0 ? -dz : dz);
    return ux*ux + uy*uy + uz*uz;
}

std::vector<Edge> build_k_closest_edges(const std::vector<Point> &pts, int K) {
    using PQItem = Edge;
    auto cmp = [](const PQItem &a, const PQItem &b){ return a.dist2 < b.dist2; };
    std::priority_queue<PQItem, std::vector<PQItem>, decltype(cmp)> pq(cmp);

    int n = pts.size();
    for (int i = 0; i < n; ++i) {
        for (int j = i+1; j < n; ++j) {
            unsigned long long d = dist2(pts[i], pts[j]);
            if ((int)pq.size() < K) pq.push({i,j,d});
            else if (d < pq.top().dist2) { pq.pop(); pq.push({i,j,d}); }
        }
    }

    std::vector<Edge> edges;
    edges.reserve(pq.size());
    while (!pq.empty()) { edges.push_back(pq.top()); pq.pop(); }
    std::sort(edges.begin(), edges.end(), [](const Edge&a,const Edge&b){return a.dist2 < b.dist2;});
    return edges;
}

std::vector<Edge> build_all_edges(const std::vector<Point> &pts) {
    std::vector<Edge> edges;
    int n = pts.size();
    edges.reserve((size_t)n*(n-1)/2);
    for (int i = 0; i < n; ++i) {
        for (int j = i+1; j < n; ++j) {
            edges.push_back({i,j,dist2(pts[i], pts[j])});
        }
    }
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b){ return a.dist2 < b.dist2; });
    return edges;
}