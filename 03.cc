#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_set.hpp>
#include <string>

import Read;

namespace {

using Point = std::pair<int, int>;
using Map = boost::unordered_flat_set<Point>;

auto grid_size = int{};

struct ArrayRead {
  auto operator()(Map& rval, const std::string& line) -> void {
    for (auto x = size_t{}; x < line.size(); ++x)
      if (line[x] == '#')
        rval.emplace(x, grid_size);
    ++grid_size;
  }
};

auto part2(const Map& input) {
  auto square_count1 = 0;
  auto square_count2 = 0;
  for (auto first = input.begin(); first != input.end(); ++first) {
    for (auto second = input.begin(); second != input.end(); ++second) {
      if (first == second)
        continue;
      auto dy = second->second - first->second;
      if (dy <= 0)
        continue;
      auto dx = second->first - first->first;
      if (dx > 0)
        continue;
      if (!input.contains(Point{first->first + dy, first->second - dx}))
        continue;
      if (!input.contains(Point{second->first + dy, second->second - dx}))
        continue;
      if (dx == 0)
        ++square_count1;
      ++square_count2;
    }
  }
  return std::pair{square_count1, square_count2};
}

}  // namespace

auto main() -> int {
  auto input = read<Map, ArrayRead>("03");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " entries";
  auto result = part2(input);
  BOOST_LOG_TRIVIAL(info) << "1: " << result.first;   // 318
  BOOST_LOG_TRIVIAL(info) << "2: " << result.second;  // 1284
}
