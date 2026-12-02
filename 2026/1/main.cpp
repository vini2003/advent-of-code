//
// Created by vini2003 on 01/12/2026.
//
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <unordered_map>

int main() {
    std::unordered_map<int, int> hits;

    auto file = std::ifstream("input");
    for (int number; file >> number;) {
        hits[number]++;
    }

    int acc = 1;
    for (int i = 0; i < 3; ++i) {
        const auto it = std::ranges::max_element(
            hits, {}, [](const auto& entry) {
                return entry.second;
            });
        acc *= it->first;
        hits.erase(it);
    }
    std::cout << acc;
}
