//
// Created by vini2003 on 08/12/2026.
//
#include <fstream>
#include <string>
#include <iostream>
#include <queue>
#include <vector>
#include <array>
#include <algorithm>
#include <charconv>
#include <cstdint>

int main() {
    std::string input;
    std::ifstream file("input");

    std::vector<std::vector<uint16_t> > neighbors;
    std::vector<uint8_t> degrees;

    int idx = 0;
    int nbx = 0;

    while (std::getline(file, input)) {
        const char *ptr = input.data();
        const char *end = ptr + input.size();

        // Parse the source light ID.
        ptr = std::from_chars(ptr, end, idx).ptr;

        while (ptr < end) {
            ++ptr; // Skip '-' or ','.

            // Parse the neighbor light ID.
            ptr = std::from_chars(ptr, end, nbx).ptr;

            if (const auto required = std::max(idx, nbx) + 1; required > neighbors.size()) {
                neighbors.resize(required);
                degrees.resize(required);
            }

            neighbors[idx].push_back(nbx);
            neighbors[nbx].push_back(idx);

            ++degrees[idx];
            ++degrees[nbx];
        }
    }

    std::array<uint16_t, 4> corners = {};

    int cdx = 0;
    for (int i = 0; i < degrees.size(); ++i) {
        if (degrees[i] == 2) {
            corners[cdx++] = i;
        }
    }

    const auto bfs = [&](const int start) {
        std::vector<int> distances(degrees.size(), -1);
        std::queue<int> search;

        distances[start] = 0;
        search.push(start);

        while (!search.empty()) {
            const int index = search.front();
            search.pop();

            for (const auto neighbor: neighbors[index]) {
                if (distances[neighbor] == -1) {
                    distances[neighbor] = distances[index] + 1;
                    search.push(neighbor);
                }
            }
        }

        return distances;
    };

    const auto distances_a = bfs(corners[0]);

    int adjacent = corners[1];

    for (const auto &corner_index: corners) {
        if (corner_index != corners[0] &&
            distances_a[corner_index] < distances_a[adjacent]) {
            adjacent = corner_index;
        }
    }

    const auto distances_b = bfs(adjacent);

    int center_distance = distances_a[adjacent];

    for (int i = 0; i < degrees.size(); ++i) {
        if (distances_a[i] == center_distance &&
            distances_b[i] == center_distance) {
            std::cout << "Part 1: " << i << '\n';
            break;
        }
    }

    const int side = center_distance; // N = n - 1

    const auto local_coord = [&](const int id) -> std::pair<int, int> {
        const int r = (distances_a[id] + distances_b[id] - side) / 2;
        const int c = (distances_a[id] - distances_b[id] - side) / 2;
        return {r, c};
    };


    constexpr std::pair target_1 = {47, 30};
    constexpr std::pair target_2 = {29, 59};
    constexpr std::pair target_3 = {56, 35};

    const auto [r1, c1] = local_coord(1);
    const auto [r2, c2] = local_coord(2);
    const auto [r3, c3] = local_coord(3);
    const auto [rt, ct] = local_coord(2026);

    const std::pair u = {r2 -r1, c2 - c1};
    const std::pair v = {r3 - r1, c3 - c1};
    const std::pair t = {rt - r1, ct - c1};

    const std::pair U = {target_2.first - target_1.first, target_2.second - target_1.second};
    const std::pair V = {target_3.first - target_1.first, target_3.second - target_1.second};

    bool found = false;

    for (int swap_axes = 0; swap_axes < 2 && !found; ++swap_axes) {
        for (int sx: {-1, 1}) {
            for (int sy : {-1, 1}) {
                const auto transform = [&](const std::pair<int, int> p) -> std::pair<int, int> {
                    const int a = swap_axes ? p.second : p.first;
                    const int b = swap_axes ? p.first : p.second;
                    return {sx * a, sy * b};
                };

                if (transform(u) == U && transform(v) == V) {
                    const auto [dx, dy] = transform(t);
                    std::cout << "Part 2: " << (target_1.first + dx) << ',' << (target_1.second + dy) << '\n';
                    found = true;
                    break;
                }
            }
        }
    }

    std::cout << std::endl;
}
