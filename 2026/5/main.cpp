//
// Created by vini2003 on 08/12/2026.
//
#include <fstream>
#include <string>
#include <vector>
#include <charconv>
#include <queue>
#include <iostream>
#include <unordered_set>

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
            if (value == 0) {
                return op.operand;
            }

            return value * 10 + op.operand;
        }
        case Type::Replace: {
            std::vector<int> digits = {};
            do {
                int v = value % 10;
                if (v == op.operand) {
                    v = op.replacement;
                }
                digits.push_back(v);
                value /= 10;
            } while (value > 0);
            value = 0;
            int mul = 1;
            for (int digit: digits) {
                value += digit * mul;
                mul *= 10;
            }
            return value;
        }
        case Type::Backspace: {
            return value / 10;
        }
        case Type::Octal: {
            int result = 0;
            int place = 1;

            while (value > 0) {
                result += (value & 0b111) * place;

                value >>= 3;
                place *= 10;
            }

            return result;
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

    std::unordered_set<uint32_t> states = { 0 };
    std::queue<std::pair<int, int> > search = {};

    int ref_state = 0;
    int ref_depth = 0;

    int check_state = 0;

    int p1_sum = 0;
    int p2_sum = 0;

    search.emplace(ref_state, 0);

    do {
        auto [front_state, front_depth] = search.front();
        ref_state = front_state;
        ref_depth = front_depth;

        search.pop();

        for (const auto op: operations) {
            int exec_state = execute(ref_state, op);

            int d = 0;

            check_state = exec_state;

            do {
                check_state /= 10;
                ++d;
            } while (check_state > 0);

            exec_state = d > 4 ? ref_state : exec_state;

            if (states.insert(exec_state).second) {
                search.emplace(exec_state, ref_depth + 1);

                p1_sum += exec_state * (ref_depth < 3);;
                p2_sum += exec_state;
            }
        }
    } while (!search.empty());

    std::cout << "Part 1: " << p1_sum << "\n" << "Part 2: " << p2_sum << std::endl;
}
