//
// Created by vini2003 on 02/12/2026.
//
#include <fstream>
#include <iostream>


int main() {
    std::string input = "roygbv";

    char buf[] = { 'r', 'o', 'y', 'g', 'b', 'v' };

    size_t dist = 0;
    for (size_t i = 0; i < input.size(); ++i) {
        char instruction = input.at(i);
        int d = 0;
        bool f = false;
        for (int k = 0; k < 6; ++k) {
            char c = buf[k];
            if (f && c == instruction) {
                break;
            }

            d += 1;
            k %= 6;

            f = true;
        }
        dist += d;
        for (int t = 0; t < d; ++t) {
            char f = buf[0];
            for (int u = 0; u < 5; ++u) {
                buf[u] = buf[u + 1];
            }
            buf[5] = f;
        }
    }

    std::cout << dist << std::endl;
}