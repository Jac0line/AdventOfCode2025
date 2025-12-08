#include <iostream>
#include <vector>
#include <algorithm>
#include "helper.hpp"

int main() {
    const std::string filename = "input.txt";
    auto pts = read_points_from_file(filename);
    int n = (int)pts.size();
    if (n == 0) { std::cerr << "No points read from " << filename << "\n"; return 1; }

    // --- Part 1 ---
    const int K = 1000;
    auto edges = build_k_closest_edges(pts, K);

    UnionFind uf(n);
    int processed = 0;
    for (const auto &e : edges) {
        if (processed >= (int)edges.size()) break;
        uf.unite(e.u, e.v);
        processed++;
    }

    std::vector<int> comp_size(n,0);
    for (int i=0;i<n;i++) comp_size[uf.find(i)]++;
    std::vector<int> sizes;
    for (int i=0;i<n;i++) if(comp_size[i]>0) sizes.push_back(comp_size[i]);
    std::sort(sizes.begin(),sizes.end(),std::greater<int>());
    while(sizes.size()<3) sizes.push_back(1);
    unsigned long long product = 1ULL*sizes[0]*sizes[1]*sizes[2];

    std::cout << "Part1 - Product of three largest sizes: " << product << "\n";

    // --- Part 2 ---
    auto all_edges = build_all_edges(pts);
    UnionFind uf2(n);
    for(const auto &e : all_edges){
        if(uf2.unite(e.u,e.v)){
            if(uf2.count_sets() == 1){
                unsigned long long last_edge_x_product = pts[e.u][0] * pts[e.v][0];
                std::cout << "Part2 - Product of X coords of last connected edge: " << last_edge_x_product << "\n";
                break;
            }
        }
    }

    return 0;
}