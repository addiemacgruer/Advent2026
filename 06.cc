#include <algorithm>
#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>
#include <stdexcept>
#include <string>
#include <vector>

import Read;

namespace {

using InputFormat = boost::unordered_flat_map<int, std::vector<int>>;
using Point = std::pair<int, int>;

struct StringList {
  auto operator()(InputFormat& rval, std::string& line) -> void {
    auto hyphen = line.find('-');
    auto first = std::stoi(line.substr(0, hyphen));
    auto second = std::vector<int>{};
    auto start = hyphen + 1;
    auto comma = line.find(',', start);
    while (comma != std::string::npos) {
      second.push_back(std::stoi(line.substr(start, comma)));
      start = comma + 1;
      comma = line.find(',', start);
    }
    second.push_back(std::stoi(line.substr(start)));
    rval[first] = std::move(second);
  }
};

struct Jigsaw {
  boost::unordered_flat_map<Point, int> grid;
  boost::unordered_flat_map<int, Point> placed;
  int width;
  int height;
};

auto make_the_jigsaw(
  const InputFormat& lights,
  size_t corner_choice = 0,
  bool lower = false
) -> Jigsaw {
  auto bothways =
    boost::unordered_flat_map<int, boost::unordered_flat_set<int>>{};
  for (auto& light : lights) {
    for (auto connection : light.second) {
      bothways[light.first].insert(connection);
      bothways[connection].insert(light.first);
    }
  }
  auto corners = std::vector<int>{};
  auto placed = boost::unordered_flat_map<int, Point>{};
  for (auto& both : bothways) {
    if (both.second.size() == 2)
      corners.push_back(both.first);
  }
  std::sort(corners.begin(), corners.end());
  auto selected_corner = corners.at(corner_choice);

  auto grid = boost::unordered_flat_map<Point, int>{};
  grid[Point{0, 0}] = selected_corner;
  placed[selected_corner] = Point{0, 0};

  auto& edges = bothways.at(selected_corner);
  auto first_edge = lower ? *std::min_element(edges.begin(), edges.end())
                          : *std::max_element(edges.begin(), edges.end());
  grid[Point{1, 0}] = first_edge;
  placed[first_edge] = Point{1, 0};

  auto y = int{}, top_x = int{2};
  auto width = -1, height = -1;
  while (true) {  // top edge
    auto& p_edges = bothways.at(grid.at(Point{top_x - 1, 0}));
    auto edge = 0;
    for (auto& p_edge : p_edges)
      if (bothways.at(p_edge).size() < 4 && !placed.contains(p_edge))
        edge = p_edge;
    if (edge == 0)
      throw std::runtime_error{"couldn't find edge"};
    grid[Point{top_x, y}] = edge;
    placed[edge] = Point{top_x, y};
    if (bothways.at(edge).size() == 2) {
      width = top_x + 1;
      top_x = 0;
      ++y;
      break;
    }
    ++top_x;
  }
  while (placed.size() != bothways.size()) {  // body
    for (auto x = 0; x < width; ++x) {
      auto& above_options = bothways.at(grid.at(Point{x, y - 1}));
      if (x == 0) {  // left edge
        for (auto& light : above_options) {
          if (!placed.contains(light) && bothways.at(light).size() < 4) {
            grid[Point{x, y}] = light;
            placed[light] = Point{x, y};
            goto next;
          }
        }
        throw std::runtime_error{"nothing fit at edge?"};
      } else {
        auto& left_options = bothways.at(grid.at(Point{x - 1, y}));
        for (auto& light : above_options) {
          if (placed.contains(light))
            continue;
          if (left_options.contains(light)) {
            grid[Point{x, y}] = light;
            placed[light] = Point{x, y};
            goto next;
          }
        }
        throw std::runtime_error{"nothing fit in middle?"};
      }
    next:;
    }
    ++y;
  }
  height = y;
  return {grid, placed, width, height};
}

auto part1(const InputFormat& input) {
  auto jigsaw = make_the_jigsaw(input);
  return jigsaw.grid.at(Point{jigsaw.width / 2, jigsaw.height / 2});
}

auto part2(const InputFormat& input) {
  for (auto corner = 0; corner < 4; ++corner)
    for (auto lower = 0; lower <= 1; ++lower) {
      auto jigsaw = make_the_jigsaw(input, corner, lower);
      if (jigsaw.placed[2].first - jigsaw.placed[1].first != (29 - 47))
        continue;
      if (jigsaw.placed[2].second - jigsaw.placed[1].second != (59 - 30))
        continue;
      auto dx = jigsaw.placed[1].first - 47;
      auto dy = jigsaw.placed[1].second - 30;
      return std::to_string(jigsaw.placed[2026].first - dx) + "," +
        std::to_string(jigsaw.placed[2026].second - dy);
    }
  throw std::runtime_error{"no match?"};
}

}  // namespace

auto main() -> int {
  auto input = read<InputFormat, StringList>("06");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " lines";
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);
}
