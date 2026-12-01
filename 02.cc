#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <string>

import Read;

namespace {

struct SingleString {
  auto operator()(std::string& rval, const std::string& line) -> void {
    rval = std::move(line);
  }
};

const auto rainbow = std::string{"roygbv"};
const auto longest = std::string{"rvbgyo"};

auto part1(const std::string& input) {
  auto distance = size_t{};
  auto offset = size_t{};
  for (auto c : input)
    do {
      offset = (offset + 1) % rainbow.size();
      ++distance;
    } while (rainbow[offset] != c);
  return distance;
}

auto part2(const std::string& input) {
  auto counts = boost::unordered_flat_map<char, size_t>{};
  for (auto c : input)
    ++counts[c];
  auto solution = std::string{};
  for (auto c : longest)
    solution.insert(solution.size(), counts[c], c);
  return part1(solution);
}

}  // namespace

auto main() -> int {
  auto input = read<std::string, SingleString>("02");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " lines";
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);
}
