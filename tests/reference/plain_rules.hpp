#pragma once
#include <array>
#include <bitset>
#include <cstddef>

namespace gemtest::reference {
// Test-only plain board: 0 is empty, 1..6 are ordinary colors. [y][x].
inline constexpr int Side = 8;
using Board = std::array<std::array<int, Side>, Side>;
using Mask = std::bitset<Side * Side>;
inline std::size_t index(int x, int y) { return static_cast<std::size_t>(y * Side + x); }

// Enumerate every length-three window, taking the union. Longer runs are
// covered by overlapping windows. This does not classify special matches.
inline Mask findMatches(const Board& b) {
    Mask out;
    for (int y = 0; y < Side; ++y) {
        for (int x = 0; x < Side; ++x) {
            const int v = b[y][x];
            if (v == 0) continue;
            if (x + 2 < Side && b[y][x+1] == v && b[y][x+2] == v)
                for (int i = 0; i < 3; ++i) out.set(index(x+i, y));
            if (y + 2 < Side && b[y+1][x] == v && b[y+2][x] == v)
                for (int i = 0; i < 3; ++i) out.set(index(x, y+i));
        }
    }
    return out;
}

// Ordinary gravity only: no ice, no refill, no random numbers.
inline Board applyGravity(const Board& b) {
    Board out{};
    for (int x = 0; x < Side; ++x) {
        int count = 0;
        for (int y = 0; y < Side; ++y) if (b[y][x] != 0) ++count;
        int write = Side - count;
        for (int y = 0; y < Side; ++y)
            if (b[y][x] != 0) out[write++][x] = b[y][x];
    }
    return out;
}
} // namespace gemtest::reference
