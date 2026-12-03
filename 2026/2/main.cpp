//
// Created by vini2003 on 02/12/2026.
//
#include <fstream>
#include <iostream>
#include <memory>

constexpr int DISCARD_MASK = 0b00000111;
constexpr int REMAP = 0b010'101'000'001'000'011'100;

int main() {
    std::string input;
    std::getline(std::fstream("input"), input);

    // Remap into integers right away.
    auto input_size = input.size();
    int input_count[6] = {};

    int distance = 0;
    int previous_instruction = 0;
    int minimum_instruction = 6;

    for (int i = 0; i < input_size; ++i) {
        const int k = (input.at(i) >> 2) & DISCARD_MASK; // Discard anything but the rightmost 3 bits.
        const int v = (REMAP >> (k * 3)) & 0b111; // Keep the rightmost 3 bits as they have the data after shift.

        // Part 1:
        distance += v - previous_instruction + 6 * (v <= previous_instruction);
        previous_instruction = v;

        // Part 2:
        if (v != 0 && v < minimum_instruction) {
            minimum_instruction = v;
        }

        ++input_count[v];
    }

    std::cout << "Part 1: " << distance << "\n" << "Part 2: " << input_size * 6 - (6 - minimum_instruction) << std::endl;
}
