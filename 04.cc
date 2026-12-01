#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <numeric>
#include <string>
#include <vector>

import Read;

namespace {

struct StringList {
  auto operator()(std::vector<std::string>& rval, std::string& line) -> void {
    rval.push_back(std::move(line));
  }
};

auto can_solve(const std::string& barcode, size_t repeat) {
  auto test = std::vector<char>(repeat, '?');
  for (auto i = size_t{}; i < barcode.size(); ++i) {
    if (barcode.at(i) == '?')
      continue;
    auto test_pos = i % test.size();
    if (test.at(test_pos) != '?' && test.at(test_pos) != barcode.at(i))
      return false;
    test.at(test_pos) = barcode.at(i);
  }
  return true;
}

auto get_min_repeat(const std::string& barcode) {
  for (auto repeat = size_t{1}; repeat < barcode.size(); ++repeat)
    if (can_solve(barcode, repeat))
      return repeat;
  return barcode.size();
}

auto part1(const std::vector<std::string>& input) {
  return std::accumulate(
    input.begin(), input.end(), size_t{}, [](auto total, const auto& barcode) {
      return total + get_min_repeat(barcode);
    }
  );
}

auto part2(const std::vector<std::string>& input) {
  auto barcode = std::string{};
  for (const auto& section : input)
    barcode.append(section);
  return get_min_repeat(barcode);
}

}  // namespace

auto main() -> int {
  auto input = read<std::vector<std::string>, StringList>("04");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " lines";
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);  // 8124
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);  // 1574
}
