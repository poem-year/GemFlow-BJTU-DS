#include <gem/contract.hpp>
#include <type_traits>
static_assert(gem::inRange({7,7}));
static_assert(!gem::inRange({8,0}));
static_assert(std::is_abstract_v<gem::IGameController>);
int main() { gem::Snapshot s; return s.board.size()==8 && s.board[0].size()==8 ? 0 : 1; }
