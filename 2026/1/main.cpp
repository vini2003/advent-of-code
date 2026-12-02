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

    long long p1 = 1, p2 = 1;

    for (int i = 0; i < 3; ++i) {
        const auto max = std::ranges::max_element(hits, {}, &decltype(hits)::value_type::second);
        const auto min = std::ranges::min_element(hits, {}, &decltype(hits)::value_type::second);
        p1 *= max->first;
        p2 *= min->first;
        hits.erase(max);
        hits.erase(min);
    }

    std::cout << "Part 1: " << p1 << "\n" << "Part 2: " << p2 << std::endl;
}
