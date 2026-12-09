//
// Created by vini2003 on 09/12/2026.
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
#include <unordered_map>

enum class Type {
    Absolute,
    Relative,
    Between
};

struct Instruction {
    Type type;

    Instruction *ia; // If Between, A.
    Instruction *ib; // If Between, B.

    int x; // If Absolute or Relative, X.
    int y; // If Absolute or Relative, Y.
};

struct Point {
    int x;
    int y;
};

int main() {
    std::string input;
    std::ifstream file("input");

    std::unordered_map<std::string, Instruction> instructions;

    const auto parse_int = [](std::string_view view) {
        int value = 0;

        if (view.starts_with('+')) {
            view.remove_prefix(1);
        }

        std::from_chars(view.data(), view.data() + view.size(), value);

        return value;
    };


    while (std::getline(file, input)) {
        std::string_view view(input);

        const auto split = view.find(" is ");
        const std::string name(view.substr(0, split));

        view.remove_prefix(split + 4);

        auto &instruction = instructions[name];
        instruction = {};

        if (view.starts_with("between ")) {
            instruction.type = Type::Between;

            view.remove_prefix(8);

            const auto sep = view.find(" and ");

            instruction.ia = &instructions[
                std::string(view.substr(0, sep))
            ];

            instruction.ib = &instructions[
                std::string(view.substr(sep + 5))
            ];
        } else {
            if (view.starts_with("at ")) {
                instruction.type = Type::Absolute;

                view.remove_prefix(3);
            } else {
                instruction.type = Type::Relative;

                const auto from = view.find(" from ");

                instruction.ia = &instructions[
                    std::string(view.substr(from + 6))
                ];
            }

            const auto comma = view.find(',');

            instruction.x = parse_int(view.substr(0, comma));
            instruction.y = parse_int(view.substr(comma + 1));
        }
    }

    Instruction *shovel = &instructions["SHOVEL"];
    Instruction *x = &instructions["X"];

    const auto execute = [&](this auto &&self, Instruction *instruction) -> Point {
        // Walk back til I find an Absolute.
        switch (instruction->type) {
            case Type::Absolute: {
                return {.x = instruction->x, .y = instruction->y};
            }
            case Type::Relative: {
                const auto result = self(instruction->ia);
                return {.x = instruction->x + result.x, .y = instruction->y + result.y};
            }
            case Type::Between:
                const auto result_a = self(instruction->ia);
                const auto result_b = self(instruction->ib);
                return {.x = (result_a.x + result_b.x) / 2, .y = (result_a.y + result_b.y) / 2};
        }

        return self(instruction);
    };

    const auto p1_result = execute(shovel);

    std::cout << std::format("Part 1: {},{}" , p1_result.x, p1_result.y) << '\n';

    const auto p2_result = execute(x);

    std::cout << std::format("Part 2: {},{}" , p2_result.x, p2_result.y) << '\n';
}
