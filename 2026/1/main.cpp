//
// Created by vini2003 on 01/12/2026.
//
#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>

int main() {
    std::unordered_map<int, int> hits;

    std::ifstream file("input");
    for (int n; file >> n;)
        ++hits[n];

    long long t = 1;

    for (int i = 0; i < 3; ++i) {
        const auto m = std::ranges::max_element(hits, {}, &decltype(hits)::value_type::second);
        t *= m->first;
        hits.erase(m);
    }

    std::cout << t;
}
