//
// Created by vini2003 on 09/12/2026.
//
#include <fstream>
#include <cmath>
#include <string>
#include <string_view>
#include <iostream>
#include <format>
#include <queue>
#include <vector>
#include <array>
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <unordered_map>
#include <utility>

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
    std::vector<Instruction> equations;

    const auto parse_int = [](std::string_view view) {
        int value = 0;

        if (view.starts_with('+')) {
            view.remove_prefix(1);
        }

        std::from_chars(view.data(), view.data() + view.size(), value);

        return value;
    };

    int idx = 0;

    const auto get_instruction = [&](const std::string &name) {
        auto [it, inserted] = instructions.try_emplace(name);

        if (inserted) {
            it->second.index = idx++;
        }

        return &it->second;
    };

    while (std::getline(file, input)) {
        if (!input.empty() && input.back() == '\r') {
            input.pop_back();
        }

        std::string_view view(input);

        const auto split = view.find(" is ");
        const std::string name(view.substr(0, split));

        view.remove_prefix(split + 4);

        auto *subject = get_instruction(name);
        Instruction instruction = {};
        instruction.index = subject->index;

        if (view.starts_with("between ")) {
            instruction.type = Type::Between;

            view.remove_prefix(8);

            const auto sep = view.find(" and ");

            instruction.ia = get_instruction(
                std::string(view.substr(0, sep))
            );

            instruction.ib = get_instruction(
                std::string(view.substr(sep + 5))
            );
        } else {
            if (view.starts_with("at ")) {
                instruction.type = Type::Absolute;

                view.remove_prefix(3);
            } else {
                instruction.type = Type::Relative;

                const auto from = view.find(" from ");

                instruction.ia = get_instruction(
                    std::string(view.substr(from + 6))
                );

                view = view.substr(0, from);
            }

            const auto comma = view.find(',');

            instruction.x = parse_int(view.substr(0, comma));
            instruction.y = parse_int(view.substr(comma + 1));
        }

        *subject = instruction;
        equations.push_back(instruction);
    }

    Instruction *shovel = &instructions.at("SHOVEL");
    Instruction *x = &instructions.at("X");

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

    std::cout << std::format("Part 1: {},{}", p1_result.x, p1_result.y) << std::endl;

    // Oh no.
    // Oh God.
    // We need an augmented matrix to do Gaussian elimination.

    std::vector<std::vector<double> > matrix;
    matrix.reserve(equations.size());

    // We need to build out our equation table in the matrix based on the IDs.
    // We know that we have three types of equations:
    // Ax = ${value}       Ay = ${value}      // Absolute
    // Bx - Ax = ${value}  By - Ay = ${value} // Relative
    // 2Cx - Ax - Bx = 0   2Cy - Ay - By = 0  // Between
    // Those are our terms per-equation, which we can accumulate into our matrix.
    // Our matrix is 2D, starting with the row, then the columns. Each row is one equation,
    // while the columns are based on the unique instruction indices, plus X and Y constants.

    int n = idx;

    const auto assemble = [&](const Instruction *instruction) {
        auto vec = std::vector<double>(n + 2, 0);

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

        matrix.push_back(std::move(vec));
    };

    for (const auto &equation: equations) {
        assemble(&equation);
    }

    constexpr double EPS = 1e-9;

    int p = 0;
    std::vector<int> pivot_rows(n, -1);

    for (int i = 0; i < n; ++i) {
        if (p == matrix.size()) {
            break;
        }

        int check_row = p;

        // Find the largest usable pivot at or below pivot_row.
        for (int r = p + 1; r < matrix.size(); ++r) {
            if (std::abs(matrix[r][i]) > std::abs(matrix[check_row][i])) {
                check_row = r;
            }
        }

        if (std::abs(matrix[check_row][i]) < EPS) {
            continue;
        }

        if (check_row != p) {
            std::swap(matrix[p], matrix[check_row]);
        }

        double pc = matrix[p][i];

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

        pivot_rows[i] = p;
        ++p;
    }

    // Rows without a pivot must not impose contradictory constants.
    for (int r = p; r < matrix.size(); ++r) {
        if (std::abs(matrix[r][n]) >= EPS ||
            std::abs(matrix[r][n + 1]) >= EPS) {
            std::cerr << "Part 2: Inconsistent system.\n";
            return 1;
        }
    }

    const int xdx = x->index;
    const int xr = pivot_rows[xdx];

    if (xr == -1) {
        std::cerr << "Part 2: X is not uniquely determined.\n";
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        if (i != xdx && std::abs(matrix[xr][i]) >= EPS) {
            std::cerr << "Part 2: X is not uniquely determined.\n";
            return 1;
        }
    }

    std::cout << "Part 2: "
              << std::llround(matrix[xr][n]) << ","
              << std::llround(matrix[xr][n + 1])
              << '\n';
}
