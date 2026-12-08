//
// Created by vini2003 on 04/12/2026.
//
#include <bitset>
#include <fstream>
#include <iostream>
#include <vector>
#include <immintrin.h>

constexpr int DISCARD_MASK = 0b00000111;
constexpr int MUL_MASK = 0b001'001'001'001'001'001'001'001;
constexpr int EXT_MASK = 0b001'001'001'001'001'001'001'000;
constexpr int ISOL_MASK = 0b000'000'000'000'000'000'000'111;

// This LUT differs from the one in Day 2 because we need to remap '?' to 0 (and '?' maps cleanly to '7'), so we add the
// bits for it at the start. Since we're dealing with wildcards, we want to nullify them; but in Day 2 we treated 'r' as
// '0'. Here, we do not care about their values; just the fact that they produce distinct integers. As such, we can
// remap it to '110' (3) which was previously unused, and now we have the distinct deltas.
constexpr int REMAP = 0b000'010'101'110'001'000'011'100;

// This LUT builds out the divisors for each number that we may encounter in our distances. We only have 2^7 possibilities
// here, so our mask is small.
constexpr auto DIVISOR_LUT = [] {
    std::array<int, 128> lut{};

    for (int k = 0; k < 128; ++k) {
        unsigned int invalid = 0;

        for (int d = 1; d <= 7; ++d) {
            // Since 'k' contains all possible permutations of distances, and we want to build their divisors, we must
            // first check if this permutation of 'k' contains our desired distance at all.
            // We can do that by left-shifting '1' ('0b1') into the desired check position. Notably, as distances begin
            // at '1', we do need to subtract '1' before shifting to remap '1' to '0'.
            if (!(k & (1 << (d - 1)))) {
                // If there is no match there (so, it is '0'); we skip this distance and tag no divisors.
                continue;
            }

            // Now that we know there is said distance, we find all of its divisors with modulo.
            for (int p = 1; p <= d; ++p) {
                if (d % p == 0) {
                    // And accumulate them into the invalid set; shifting by the position ('p') of the divisor. Again,
                    // as the divisor begins at '1', we must subtract '1' from it to remap it to '0' and index the right
                    // place in the invalid distance bitset.
                    invalid |= 1 << (p - 1);
                }
            }
        }

        // We now know all of the invalid distances in this bitset, and can use a simple instruction to find the
        // position of the least significant bit (the rightmost bit, therefore, the smallest distance we found) and save
        // it to the LUT.
        lut[k] = std::countr_one(invalid) + 1;
    }

    return lut;
}();


int main() {
    std::fstream file("input");
    std::string input, line;

    int acc = 0;

    while (std::getline(file, input)) {
        line += input;

        // Build a map of all values in the input.
        int p = 0;
        // Build a map of all non-wildcard positions in the input.
        int np = 0;

        // Remap input into integer bitset.
        for (int x = input.size() - 1; x >= 0; --x) {
            const int k = (input[x] >> 2) & DISCARD_MASK;
            const int v = (REMAP >> (k * 3)) & 0b111;

            // 'p' begins on the right. We want to build the number right-to-left, which means that our final number to
            // be processed will be all the way on the right (where an integer begins). So we need to do this in reverse
            // order -- start with the one that should be at the left; on the right, and keep left-shifting to move it
            // inwards.
            p <<= 3;

            // Same for 'np'.
            np <<= 3;

            // Then we can 'OR' it with 'v' (our letter value) to build our bitset.
            p |= v;

            // And for 'np', we 'OR' it with '111' times the wildcard check.
            np |= 0b111 * (v != 0);
        }

        // We now have our bitset and need to scan for the distances each letter produces, then accumulate them into a
        // single integer. We begin by declaring 'd', which will simply hold them after the XOR.
        int d = 0;

        // Now, we iterate over the letters. They can be 1, 2, 3, 4, 5, 6 (excluding '?', which is 0).
        // We start at the right of the input 'p' and keep right-shifting and extracting to annihilate its bits.
        for (int i = 0; i < 8; ++i) {
            int check = p & ISOL_MASK;

            // We then build our annihilation plane using the MUL_MASK.
            int a = MUL_MASK * check; // 'check' then fills every spot in 'a', because integer multiplication is simply
                                      // left-shift by two.

            // We then need to 'XOR' the bits in 'a' with 'p', to see where in 'p' the 'a' bits occur.
            int r = (a ^ p) * (check != 0);

            // But 'XOR' produces a '1' when two bits are different, and a '0' whenever they're identical.
            // In the case of a wildcard, we don't know if they're different or not after the result.
            // A 'XOR' may produce '3' from '3 ^ 0', but '0' is not a valid character as wildcard distances don't count.
            // We need to eliminate the distances produced by wildcards, which can be done by doing 'AND' between the
            // 'XOR' results, and the non-wildcard bitset, as 'AND' maintains '1' where '1 & 1' but drops it when
            // '1 & 0', and the wildcards there are all '0'.
            r &= np;

            // Now we shift 'p' by 3 bits to remove what we've already checked.
            p >>= 3;

            // Same for 'np'.
            np >>= 3;

            // Now, we accumulate these conflicting distances into our 'd' variable.
            // We've already shifted 'p' and 'np', so we don't need to shift into 'd' nor shift 'd' itself.
            d |= r;
        }

        // We now need to flatten the accumulated distances into a LUT-indexable set by compressing their 3-bit numbers
        // into a single integer. Since each distance clearly maps to a position from [0, 6], we can interpret the 3-bit
        // set literally, left-shift '1' by it, and write a '1' there.

        // The first thing we want to do is collapse our 3-bit integers into their last remaining slots.
        // Since 'OR' can be used to accumulate the bits, we can shift-and-accumulate using this technique, and, if the
        // 3-bit sequences contain any '1', in any spot, they'll end up on the slot at the end.
        uint32_t collapsed = d | (d >> 1) | (d >> 2);

        // Then, we need to extract the lowest bits of them to build our key. There is a purpose-made instruction in
        // x86 for this, called '_pext_u32'. It selects the bits based on our mask and packs them consecutively from
        // right to left.
        uint32_t key = _pext_u32(collapsed, EXT_MASK);

        // We now have the distances that occur; and can index into the LUT.
        const int result = DIVISOR_LUT[key];

        // And 'result' is the smallest distance; so we can add it to our accumulator.
        acc += result;
    }

    std::cout << "Part 1: " << acc;

    // Now, for Part 2, I sincerely cannot, in good faith, solve it in a hyper-optimized fashion again; that took me two
    // whole hours and I do not have the time. Let's do it the stupid way.

    // First, save into 'n' how many characters we have.
    const int n = line.size();

    // Then, save into 'known' how many non-'?' characters we have.
    std::vector<std::pair<int, char>> known;

    for (int i = 0; i < n; ++i) {
        if (line[i] != '?') {
            known.emplace_back(i, line[i]);
        }
    }

    // conflicts[d] indicates whether two different known
    // characters exist at distance d from one another.
    std::vector<uint8_t> conflicts(n, 0);

    // Now we just iterate over the known letters...
    for (int i = 0; i < known.size(); ++i) {
        // And find whichever ones come in front of it.
        for (int j = i + 1; j < known.size(); ++j) {
            // Distance is based on the indices, so we get it easily.
            const int d = known[j].first - known[i].first;

            // And we can accumulate the conflicts based on the distance.
            // At position 'd', we 'OR' with the comparison; if the letters differ, we have a conflict there.
            conflicts[d] |= (known[i].second != known[j].second);
        }
    }

    // We can now check all the ascending pattern lengths in ascending order.
    // This is a brute-force approach to get this day over with!
    for (int p = 1; p <= n; ++p) {
        bool valid = true;

        // If any multiple of 'p' contains a conflict, then 'p' cannot be a valid repeating pattern length.
        // We're looking for multiples of it; our repeating pattern must have a guaranteed empty spot ('0', no conflict)
        // at any position that is a multiple of 'p'.
        for (int d = p; d < n; d += p) {
            if (conflicts[d]) {
                valid = false;
                break;
            }
        }

        // The first valid pattern length is our answer.
        if (valid) {
            std::cout << "Part 2: " << p << '\n';
            break;
        }
    }
}
