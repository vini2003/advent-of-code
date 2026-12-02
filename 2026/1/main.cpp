//
// Created by vini2003 on 01/12/2026.
//
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <ranges>
#include <unordered_map>

int main() {
    std::unordered_map<int, int> hits;

    for (std::ifstream file("input"); auto number : std::views::istream<int>(file)) {
        ++hits[number];
    }

    std::array<std::pair<int, int>, 3> top;
    auto count = [](const auto& p) { return p.second; };
    std::ranges::partial_sort_copy(hits, top, std::ranges::greater{}, count, count);

    std::cout << std::ranges::fold_left(top | std::ranges::views::keys, 1LL, std::multiplies{});
}
