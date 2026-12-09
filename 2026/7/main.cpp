//
// Created by vini2003 on 09/12/2026.
//
#include <fstream>
#include <cmath>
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
    int index = 0;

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

    int idx = 0;

    while (std::getline(file, input)) {
        std::string_view view(input);

        const auto split = view.find(" is ");
        const std::string name(view.substr(0, split));

        view.remove_prefix(split + 4);

        auto &instruction = instructions[name];
        instruction = {};
        instruction.index = idx++;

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

    std::cout << std::format("Part 1: {},{}", p1_result.x, p1_result.y) << '\n';

    // Oh no.
    // Oh God.
    // We need an NxN matrix to do Gaussian elimination.

    std::vector<std::vector<double> > matrix;

    // We need to build out our inequality table in the matrix based on the IDs.
    // We know that we have three types of equations:
    // Ax = ${value}       Bx = ${value}      // Absolute
    // Bx - Ax = ${value}  By - Ay = ${value} // Relative
    // 2Cx - Ax - Bx = 0   2Cy - Ay - By = 0  // Between
    // Those are our terms per-equation, which we can accumulate into our matrix if it is resized dynamically.
    // Our matrix is 2D, starting with the row, then the columns. Therefore, our row is the index of the visit, whilst
    // the rows are based on the instruction index.
    int row = 0;

    int n = instructions.size();

    const auto assemble = [&](this auto &&self, Instruction *instruction) {
        auto vec = std::vector<double>(n + 2, 0);
        matrix.push_back(std::move(vec));

        switch (instruction->type) {
            case Type::Absolute: {
                vec[instruction->index] += 1;
                vec[n] = instruction->x;
                vec[n + 1] = instruction->y;
                break;
            }
            case Type::Relative: {
                vec[instruction->index] += 1;
                vec[instruction->ia->index] -= 1;

                vec[n] = instruction->x;
                vec[n + 1] = instruction->y;
                break;
            }
            case Type::Between: {
                vec[instruction->index] += 2;
                vec[instruction->ia->index] -= 1;
                vec[instruction->ib->index] -= 1;
                break;
            }
        }

        ++row;
    };

    assemble(x);

    constexpr double EPS = 1e-9;

    int p = 0;

    for (int i = 0; i < n; ++i) {
        int check_row = p;

        // Find a usable pivot at or below pivot_row.
        while (check_row < matrix.size() && matrix[check_row][i] < EPS) {
            ++check_row;
        }

        if (check_row == matrix.size()) {
            continue;
        }

        if (check_row != p) {
            std::swap(matrix[p], matrix[check_row]);
        }

        double pc = matrix[check_row][i];

        for (int k = 0; k < n + 2; ++k) {
            matrix[p][k] /= pc;
        }

        for (int r = 0; r < matrix.size(); ++r) {
            if (r == p) {
                continue; // Skip our own row.
            }

            const double factor = matrix[r][i];

            if (std::abs(factor) < EPS) {
                continue; // Skip empty columns.
            }

            for (int k = 0; k < n + 2; ++k) {
                matrix[r][k] -= matrix[p][k] * factor;
            }
        }

        ++p;
    }

    const int xdx = instructions.at("X").index;

    std::cout << "Part 2: "
              << std::llround(matrix[xdx][n]) << ","
              << std::llround(matrix[xdx][n + 1])
              << '\n';
}
