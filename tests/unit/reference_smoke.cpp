#include "fixtures/plain_cases.hpp"
#include <iostream>
#include <random>
#include <string>

using namespace gemtest::reference;
namespace f = gemtest::fixtures;

int failures = 0;
void check(bool ok, const std::string& name) {
    if (!ok) { ++failures; std::cerr << "FAIL: " << name << '\n'; }
}
int main() {
    check(findMatches(f::noMatches()).none(), "no run");
    check(findMatches(f::square()).none(), "connected square is not a run");
    check(findMatches(Board{}).none(), "empty cells are not gems");
    Mask expected;
    for (int i = 2; i <= 4; ++i) { expected.set(index(i,3)); expected.set(index(3,i)); }
    check(findMatches(f::cross()) == expected && expected.count() == 5, "cross union");
    expected.reset();
    for (int x = 3; x < 8; ++x) expected.set(index(x,7));
    check(findMatches(f::edgeRun()) == expected, "five-run on last row");
    Board holes{}, fallen{};
    holes[0][7] = 1; holes[3][7] = 2; holes[6][7] = 3;
    fallen[5][7] = 1; fallen[6][7] = 2; fallen[7][7] = 3;
    check(applyGravity(holes) == fallen, "gravity preserves order at right edge");
    // A small reproducible self-check of the reference, not the production engine.
    std::mt19937 rng(20261218u);
    for (int n = 0; n < 100; ++n) {
        Board b{};
        for (auto& row : b) for (auto& v : row) v = static_cast<int>(rng() % 7u);
        auto once = applyGravity(b);
        check(applyGravity(once) == once, "gravity idempotence, seed=20261218 case=" + std::to_string(n));
    }
    if (failures == 0) std::cout << "Reference self-checks passed (not production tests).\n";
    return failures == 0 ? 0 : 1;
}
