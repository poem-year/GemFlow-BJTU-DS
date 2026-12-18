#pragma once
#include "reference/plain_rules.hpp"

namespace gemtest::fixtures {
using reference::Board;
inline Board noMatches() {
    Board b{};
    for (int y = 0; y < reference::Side; ++y)
        for (int x = 0; x < reference::Side; ++x)
            b[y][x] = (x + 2*y) % 5 + 1;
    return b;
}
inline Board cross() {
    auto b = noMatches();
    for (int i = 2; i <= 4; ++i) { b[3][i] = 6; b[i][3] = 6; }
    return b;
}
inline Board square() {
    auto b = noMatches();
    b[2][2] = b[2][3] = b[3][2] = b[3][3] = 6;
    return b;
}
inline Board edgeRun() {
    auto b = noMatches();
    for (int x = 3; x < 8; ++x) b[7][x] = 6;
    return b;
}
} // namespace gemtest::fixtures
