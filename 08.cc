#include <boost/log/trivial.hpp>
#include <cmath>
#include <string>

namespace {

struct Input {
  std::string seed;
  size_t start;
  int length;
};

#if 0
auto input = Input{"abcde", 60, 8};
#else
auto input = Input{"qwdbpkgr", 1614, 16};
#endif

auto p2inc = size_t{100000000000000};

auto triangular(size_t n) {
  return n * (n + 1) / 2;
}

auto inv_t(size_t t) {
  auto start = size_t(std::sqrt(2 * t));
  while (triangular(start) < t)
    ++start;
  return start;
}

auto character_at(const Input& input, size_t pos) -> char {
  if (pos <= input.seed.size())
    return input.seed.at(pos - 1);
  auto i = inv_t(pos - input.seed.size());
  auto t = triangular(i + 1) + input.seed.size();
  auto offset = t - pos - 1;
  return character_at(input, offset);
}

auto part1(const Input& input) {
  auto result = std::string{};
  for (auto i = 0; i < input.length; ++i)
    result.push_back(character_at(input, input.start + i));
  return result;
}

auto part2(Input& input) {
  return part1({input.seed, input.start + p2inc, input.length});
}

}  // namespace

auto main() -> int {
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);
}
