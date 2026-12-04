//
// Created by vini2003 on 03/12/2026.
//
#include <bitset>
#include <fstream>
#include <iostream>
#include <ranges>
#include <string>

constexpr int HASHTAG_BITS  = 0b0010'0011;
constexpr int ASTERISK_BITS = 0b0010'1010;

constexpr int INPUT_WIDTH = 141;
constexpr int INPUT_HEIGHT = 141;

std::string p(int a, int b) {
    return std::format("[{}, {}]", a, b);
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
            if (const char o = line.at(c); o != '\n') {
                cells.set(l * INPUT_WIDTH + c, o == '#');
            }
        }

        ++l;
    }

    int squares = 0;

    for (int i = 0; i < INPUT_HEIGHT; ++i) {
        for (int k = 0; k < INPUT_WIDTH; ++k) {
            if (cells[i * INPUT_WIDTH + k]) {
                int id = i + 1;
                int kd = k + 1;

                while (id < INPUT_HEIGHT && kd < INPUT_WIDTH) {
                    if (cells[id * INPUT_WIDTH + kd]) {
                        if (cells[id * INPUT_WIDTH + k] && cells [i * INPUT_WIDTH + kd]) {
                            ++squares;
                        }
                    }

                    ++id;
                    ++kd;
                }
            }
        }
    }

    std::cout << squares << '\n';
}