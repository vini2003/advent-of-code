//
// Created by vini2003 on 08/12/2026.
//
#include <bitset>
#include <array>
#include <cstdint>
#include <string_view>
#include <fstream>
#include <string>
#include <vector>
#include <charconv>
#include <iostream>

constexpr auto OCTAL_LUT = [] {
    std::array<uint16_t, 10'000> lut = {};

    for (int i = 1; i < 10'000; ++i) {
        lut[i] = lut[i >> 3] * 10 + (i & 7);
    }

    return lut;
}();

enum class Type {
    Multiply,
    Divide,
    Append,
    Replace,
    Backspace,
    Octal
};

struct Operation {
    Type type;
    int operand;
    int replacement; // If it's a 'Replace' operation.
};

int execute(int value, Operation op) {
    switch (op.type) {
        case Type::Multiply: {
            return value * op.operand;
        }
        case Type::Divide: {
            return value / op.operand;
        }
        case Type::Append: {
            return value * 10 + op.operand;
        }
        case Type::Replace: {
            int result = 0;
            int mul = 1;

            do {
                int digit = value % 10;

                digit += (op.replacement - digit) * (digit == op.operand);

                result += digit * mul;

                value /= 10;

                mul *= 10;
            } while (value > 0);

            return result;
        }
        case Type::Backspace: {
            return value / 10;
        }
        case Type::Octal: {
            return OCTAL_LUT[value];
        }
    }

    return value;
}

int main() {
    std::string input;
    std::getline(std::fstream("input"), input);

    std::vector<Operation> operations;

    std::string_view view(input);

    size_t pos = 0;

    while ((pos = view.find('[', pos)) != std::string_view::npos) {
        const size_t end = view.find(']', pos + 1);

        if (end == std::string_view::npos) {
            break;
        }

        const auto op = view.substr(pos + 1, end - pos - 1);
        if (op.empty()) {
            break;
        }

        const auto c = op[0];

        Operation operation = {};

        if (c == '/') {
            operation.type = Type::Divide;
            const auto operand = op.substr(1);
            std::from_chars(operand.data(), operand.data() + operand.size(), operation.operand);
        } else if (c == '*') {
            operation.type = Type::Multiply;
            const auto operand = op.substr(1);
            std::from_chars(operand.data(), operand.data() + operand.size(), operation.operand);
        } else if (c >= '0' && c <= '9') {
            const auto swap = op.find("->");
            if (swap != std::string_view::npos) {
                const auto operand = op.substr(0, swap);
                const auto replacement = op.substr(swap + 2);

                operation.type = Type::Replace;
                std::from_chars(operand.data(), operand.data() + operand.size(), operation.operand);
                std::from_chars(replacement.data(), replacement.data() + replacement.size(), operation.replacement);
            } else {
                operation.type = Type::Append;
                std::from_chars(op.data(), op.data() + op.size(), operation.operand);
            }
        } else if (c == 'b') {
            operation.type = Type::Backspace;
        } else if (c == 'o') {
            operation.type = Type::Octal;
        }

        operations.push_back(operation);

        pos = end + 1;
    }

    std::array<uint8_t,10'000> states;
    std::array<uint16_t, 10'000> search;

    int head = 0;
    int tail = 0;

    int depth = 0;

    int p1_sum = 0;
    int p2_sum = 0;

    states[0] = true;
    search[tail++] = 0;

    while (head < tail) {
        const int layer_end = tail;

        while (head < layer_end) {
            const int ref_state = search[head++];

            for (const auto op: operations) {
                int exec_state = execute(ref_state, op);
                if (exec_state >= 10'000) {
                    continue;
                }

                if (!states[exec_state]) {
                    states[exec_state] = true;

                    search[tail++] = exec_state;

                    p2_sum += exec_state;
                }
            }
        }

        ++depth;

        if (depth <= 3) {
            p1_sum = p2_sum;
        }
    }

    std::cout << "Part 1: " << p1_sum << "\n" << "Part 2: " << p2_sum << std::endl;
}
