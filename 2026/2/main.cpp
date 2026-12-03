//
// Created by vini2003 on 02/12/2026.
//
#include <fstream>
#include <iostream>
#include <memory>

constexpr int DISCARD_MASK = 0b00000111;
constexpr int REMAP = 0b010'101'000'001'000'011'100;

int calc_distance(const std::unique_ptr<int[]>& input, int input_size) {
    int d = 0;
    for (int i = 0; i < input_size; ++i) {
        const int v = input[i];
        const int t = d % 6;
        d += (v - t + 6 - 1) % 6 + 1;
    }
    return d;
}

int main() {
    std::string input; // = "groovyyoyo";
    std::getline(std::fstream("input"), input);

    // Remap into integers right away.
    auto input_size = input.size();
    auto input_int = std::make_unique<int[]>(input_size);
    int input_count[6] = {};
    for (int i = 0; i < input_size; ++i) {
        const char c = input.at(i);
        const int k = (c >> 2) & DISCARD_MASK;
        const int v = (REMAP >> (k * 3)) & 0b111; // Keep the rightmost 3 bits as they have the data after shift.
        input_int[i] = v;
        ++input_count[v];
    }

    std::cout << calc_distance(input_int, input_size) << std::endl;

    input_int[0] = 0;
    input_count[0] -= 1;

    for (int i = 1; i < input_size; ++i) {
        int instruction = input_int[i - 1];

        int best_distance = -1;
        int new_instruction = instruction;

        for (int t = 0; t < 6; ++t) {
            int d = (t - instruction + 6 - 1) % 6 + 1;
            if (input_count[t] > 0 && d > best_distance) {
                best_distance = d;
                new_instruction = t;
            }
        }

        input_count[new_instruction] -= 1;

        input_int[i] = new_instruction;
    }

    std::cout << calc_distance(input_int, input_size) << std::endl;
}
