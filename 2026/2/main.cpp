//
// Created by vini2003 on 02/12/2026.
//
#include <fstream>
#include <iostream>

constexpr int DISCARD_MASK = 0b00000111;
constexpr int REMAP = 0b010'101'000'001'000'011'100;

int main() {
    std::string input;
    std::getline(std::fstream("input"), input);

    int laps = 0;
    int previous_instruction = 0;
    int minimum_instruction = 6;

    for (const char i : input) {
        const int k = (i >> 2) & DISCARD_MASK;
        const int v = (REMAP >> (k * 3)) & 0b111;

        laps += v <= previous_instruction;
        previous_instruction = v;

        if (v != 0 && v < minimum_instruction) {
            minimum_instruction = v;
        }
    }

    std::cout << "Part 1: " << laps * 6 + previous_instruction << "\n" << "Part 2: " << input.size() * 6 - (6 - minimum_instruction) << std::endl;
}
