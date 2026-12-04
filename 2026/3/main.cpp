//
// Created by vini2003 on 03/12/2026.
//
#include <bitset>
#include <fstream>
#include <iostream>
#include <ranges>
#include <set>
#include <string>

constexpr int HASHTAG_BITS  = 0b0010'0011;
constexpr int ASTERISK_BITS = 0b0010'1010;

constexpr int INPUT_WIDTH = 141;
constexpr int INPUT_HEIGHT = 141;

std::string p(int a, int b) {
    return std::format("[{}, {}]", a, b);
}

constexpr int idx(int x, int y) {
    return y * INPUT_WIDTH + x;
}

constexpr bool valid(int x, int y) {
    return x >= 0 && x < INPUT_WIDTH &&
        y >= 0 && y < INPUT_HEIGHT;
}

int main() {
    // 1. Reading the input into a string.
    std::string input;

    // 2. Mapping the input into a computer-readable bitset.
    std::ifstream file("input", std::ios::binary | std::ios::ate);

    std::string data (file.tellg(), '\0');

    file.seekg(0);
    file.read(data.data(), data.size());

    std::bitset<INPUT_WIDTH * INPUT_HEIGHT> cells;

    int l = 0;

    for (auto range : data | std::views::split('\n')) {
        std::string_view line(range.begin(), range.end());
        for (int c = 0; c < line.size(); ++c) {
            cells[l * INPUT_WIDTH + c] = line[c] == '#';
        }

        ++l;
    }

    std::set<int> hashes;

    int aa_squares = 0;
    int o_squares = 0;

    for (int y = 0; y < INPUT_HEIGHT; ++y) {
        for (int x = 0; x < INPUT_WIDTH; ++x) {
            if (cells[y * INPUT_WIDTH + x]) {
                // Part 1: Axis-Aligned Squares.
                {
                    int yd = y + 1;
                    int xd = x + 1;

                    while (yd < INPUT_HEIGHT && xd < INPUT_WIDTH) {
                        if (cells[yd * INPUT_WIDTH + xd]) {
                            if (cells[yd * INPUT_WIDTH + x] && cells [y * INPUT_WIDTH + xd]) {
                                ++aa_squares;
                            }
                        }

                        ++yd;
                        ++xd;
                    }
                }

                // Part 2: Rotated Squares.
                {
                    // We start with a square corner.
                    // A square has equal sides and its angles must be 90 degrees.
                    // The dumb approach is to find the direction from each '#' to each other, rotate them by 90 deg
                    // four times in a row, and then we know we have a square.

                    // 1. Re-start our search.
                    for (int ry = y; ry < INPUT_HEIGHT; ++ry) {
                        for (int rx = x; rx < INPUT_WIDTH; ++rx) {
                            if (!cells[idx(rx, ry)]) continue;
                            if (rx == x || ry == y) continue;

                            // Find the delta.
                            int dx = rx - x;
                            int dy = ry - y;

                            // This delta goes from p0 to p1.
                            // If rotated by 90 degrees, it gives me p2.
                            int p2x = x - dy;
                            int p2y = y + dx;
                            if (!valid(p2x, p2y)) continue;

                            // Likewise, I can go from p2 to p3.
                            int p3x = p2x + dx;
                            int p3y = p2y + dy;
                            if (!valid(p3x, p3y)) continue;

                            o_squares += cells[idx(p2x, p2y)] && cells[idx(p3x, p3y)];
                        }
                    }
                }
            }
        }
    }

    std::cout << "Part 1: " << aa_squares << "\n" << "Part 2: " << aa_squares + o_squares << std::endl;
}