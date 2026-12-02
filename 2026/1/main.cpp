//
// Created by vini2003 on 01/12/2026.
//
#include <fstream>
#include <filesystem>
#include <iostream>
#include <unordered_map>
#include <vector>

int main() {
    auto hits = std::unordered_map<int, int>();

    auto file = std::ifstream("input");
    for (std::string line; std::getline(file, line);) {
        hits[std::stoi(line)]++;
    }

    auto top = std::vector<int>{};
    for (int i = 0; i < 3; ++i) {
        auto max = std::max_element(hits.begin(), hits.end(), [](const auto &x, const auto &y) {
            return x.second < y.second;
        })->first;

        top.push_back(max);
        hits.erase(max);
    }

    std::cout << top[0] * top[1] * top[2];
}
