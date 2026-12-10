#include <algorithm>
#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>
#include <stdexcept>
#include <string>

import Read;

namespace {

using Point = std::pair<int, int>;
template <class Key, class Value>
using Map = boost::unordered_flat_map<Key, Value>;
template <class Value>
using Set = boost::unordered_flat_set<Value>;

struct Maze {
  Set<Point> path;
  Set<Point> shelters;
  std::vector<std::vector<Point>> robots;
};
using Input = Maze;

enum Side { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8 };

auto directions = boost::unordered_flat_map<int, Point>{
  {UP, {0, -1}},
  {DOWN, {0, 1}},
  {LEFT, {-1, 0}},
  {RIGHT, {1, 0}},
};

auto add(const Point& a, const Point& b) {
  return Point{a.first + b.first, a.second + b.second};
}

auto opposite(int s) {
  switch (s) {
    case UP:
      return DOWN;
    case DOWN:
      return UP;
    case LEFT:
      return RIGHT;
    case RIGHT:
      return LEFT;
  }
}

struct Parser {
  int y = 0;
  auto operator()(Input& rval, std::string& line) -> void {
    if (y == 0 || line.empty()) {
      rval.robots.emplace_back();
    }
    for (auto x = 0; x < line.size(); ++x) {
      switch (line.at(x)) {
        case 'S':
          rval.shelters.emplace(x, y);
          rval.path.emplace(x, y);
          break;
        case '@':
          rval.robots.back().emplace_back(x, y);
          rval.path.emplace(x, y);
          break;
        case '.':
          rval.path.emplace(x, y);
          break;
        case '#':
          break;
        default:
          throw std::runtime_error{"character"};
      }
    }
    ++y;
  }
};

auto distance_to_shelter(const Input& input, const Point& robot) -> size_t {
  auto been = Set<Point>{};
  auto next = Set<Point>{};
  next.insert(robot);
  auto steps = size_t{};
  while (true) {
    ++steps;
    auto next_steps = Set<Point>{};
    for (auto& n : next) {
      been.insert(n);
      for (auto& direction : directions) {
        auto adj = add(n, direction.second);
        if (input.shelters.contains(adj))
          goto found;
        if (!input.path.contains(adj))
          continue;
        if (been.contains(adj) || next.contains(adj))
          continue;
        next_steps.insert(adj);
      }
    }
    std::swap(next, next_steps);
  }
found:
  return steps;
}

auto distance_to_shelters(const Input& input, const std::vector<Point>& robots)
  -> size_t {
  auto been = Set<std::vector<Point>>{};
  auto next = Set<std::vector<Point>>{};
  next.insert(robots);
  auto steps = size_t{};
  while (true) {
    ++steps;
    auto next_steps = Set<std::vector<Point>>{next.size() * 2};
    if (next.empty())
      throw std::runtime_error{"out of nexts"};
    for (auto& n : next) {
      been.insert(n);
      for (auto& direction : directions) {
        auto next_pos = std::vector<Point>{};
        auto shelter = true;
        for (auto& robot : n) {
          auto adj = add(robot, direction.second);
          if (!input.path.contains(adj))
            adj = robot;
          shelter &= input.shelters.contains(adj);
          next_pos.push_back(adj);
        }
        if (shelter)
          goto found;
        if (been.contains(next_pos) || next.contains(next_pos))
          continue;
        next_steps.insert(next_pos);
      }
    }
    std::swap(next, next_steps);
  }
found:
  return steps;
}

auto part1(const Input& input) {
  auto rval = size_t{1};
  for (auto& robot_set : input.robots) {
    auto values = size_t{};
    for (auto& robot : robot_set)
      values += distance_to_shelter(input, robot);
    rval *= values;
  }
  return rval;
}

auto part2(const Input& input) {
  auto rval = size_t{1};
  for (auto& robots : input.robots)
    rval *= distance_to_shelters(input, robots);
  return rval;
}

}  // namespace

auto main() -> int {
  auto input = read<Input, Parser>("10");
  BOOST_LOG_TRIVIAL(info) << "Day 10: read " << input.path.size();
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);
}
