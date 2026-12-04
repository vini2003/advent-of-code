//
// Created by vini2003 on 03/12/2026.
//
#include <bitset>
#include <fstream>
#include <iostream>
#include <ranges>
#include <string>

constexpr int INPUT_WIDTH = 141;
constexpr int INPUT_HEIGHT = 141;

static constexpr bool valid(const int x, const int y) {
    return x >= 0 && x < INPUT_WIDTH &&
        y >= 0 && y < INPUT_HEIGHT;
}

int main() {
    std::ifstream file("input");
    const std::string data(std::istreambuf_iterator{file}, {});

    const size_t stride = data.find('\n') + 1;

    auto occupied = [&](const int x, const int y) {
        return data[y * stride + x] == '#';
    };

    int aa_squares = 0;
    int o_squares = 0;

    for (int y = 0; y < INPUT_HEIGHT; ++y) {
        for (int x = 0; x < INPUT_WIDTH; ++x) {
            if (occupied(x, y)) {
                {
                    for (int ry = y; ry < INPUT_HEIGHT; ++ry) {
                        for (int rx = x; rx < INPUT_WIDTH; ++rx) {
                            if (!occupied(rx, ry)) continue;

                            const int dx = rx - x;
                            if (dx == 0) continue;

                            const int dy = ry - y;

                            const int p2x = x - dy;
                            const int p2y = y + dx;
                            if (!valid(p2x, p2y)) continue;

                            const int p3x = p2x + dx;
                            const int p3y = p2y + dy;
                            if (!valid(p3x, p3y)) continue;

                            if (occupied(p2x, p2y) && occupied(p3x, p3y)) {
                                if (dy == 0) {
                                    ++aa_squares;
                                } else {
                                    ++o_squares;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    std::cout << "Part 1: " << aa_squares << "\n" << "Part 2: " << aa_squares + o_squares << std::endl;
}