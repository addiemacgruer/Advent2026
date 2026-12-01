#include <algorithm>
#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_map_fwd.hpp>
#include <string>

import Read;

namespace {

struct IntParse {
  auto operator()(std::vector<int>& rval, const std::string& line) -> void {
    rval.emplace_back(std::stoi(line));
  }
};

auto parts(const std::vector<int>& input) {
  auto count = boost::unordered_flat_map<int, int>{1000};
  for (const auto& entry : input)
    ++count[entry];
  auto sort = std::vector<std::pair<int, int>>{count.begin(), count.end()};
  std::sort(sort.begin(), sort.end(), [](auto& a, auto& b) {
    return a.second > b.second;
  });
  auto part1 = sort[0].first * sort[1].first * sort[2].first;
  auto size = sort.size();
  auto part2 =
    sort[size - 1].first * sort[size - 2].first * sort[size - 3].first;
  return std::pair{part1, part2};
}

}  // namespace

auto main() -> int {
  auto lines = read<std::vector<int>, IntParse>("01");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << lines.size() << " lines";
  auto [part1, part2] = parts(lines);
  BOOST_LOG_TRIVIAL(info) << "1: " << part1;
  BOOST_LOG_TRIVIAL(info) << "2: " << part2;
}
