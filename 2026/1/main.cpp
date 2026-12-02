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

    std::array<std::pair<int, int>, 3> top;
    std::partial_sort_copy(
        hits.begin(), hits.end(),
        top.begin(), top.end(),
        [](const auto& a, const auto& b) {
            return a.second > b.second;
        });

    std::cout << top.at(0).first * top.at(1).first * top.at(2).first;
}
