#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>
#include <stdexcept>
#include <string>

import Read;

namespace {

using Point = std::pair<int, int>;
using Input = boost::unordered_flat_map<Point, char>;

auto add(const Point& a, const Point& b) {
  return Point{a.first + b.first, a.second + b.second};
}

int height = 0;

enum Side { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8 };

auto shapes = boost::unordered_flat_map<char, char>{
  {'#', 0},
  {'|', UP | DOWN},
  {'-', LEFT | RIGHT},
  {'F', DOWN | RIGHT},
  {'7', DOWN | LEFT},
  {'L', UP | RIGHT},
  {'J', UP | LEFT},
  //  {'.', UP | DOWN | LEFT | RIGHT},
};

auto costs = boost::unordered_flat_map<char, int>{
  {'#', 0}, {'.', 0}, {'|', 2},  {'-', 3},
  {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},
};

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

auto directions = boost::unordered_flat_map<int, Point>{
  {UP, {0, -1}},
  {DOWN, {0, 1}},
  {LEFT, {-1, 0}},
  {RIGHT, {1, 0}},
};

struct Parser {
  auto operator()(Input& rval, std::string& line) -> void {
    for (auto x = 0; x < line.size(); ++x)
      rval.insert({Point{x, height}, line.at(x)});
    ++height;
  }
};

auto shape_with_sides(int t) {
  for (auto& shape : shapes)
    if (shape.second == t)
      return shape.first;
  throw std::runtime_error{"???"};
}

auto evaluate_square(Input& input, Point p) -> bool {
  auto must_side = 0;
  auto must_sides = 0;
  auto possible_side = 0;
  auto possible_sides = 0;
  for (auto& direction : directions) {
    auto adj_p = add(p, direction.second);
    if (!input.contains(adj_p)) {  // edge or corner
      continue;
    }
    auto adj_s = input.at(adj_p);
    if (adj_s == '.') {
      ++possible_sides;
      possible_side |= direction.first;
      continue;
    }
    auto adj_con = shapes.at(adj_s);
    if (adj_con & opposite(direction.first)) {
      ++must_sides;
      ++possible_sides;
      must_side |= direction.first;
      possible_side |= direction.first;
    }
  }
  auto side = 0;
  if (must_sides == 2)
    side = must_side;
  else if (possible_sides == 2)
    side = possible_side;
  else
    return false;

  auto shape = shape_with_sides(side);
  input[p] = shape;
  return true;
}

auto repair(Input input) {
  while (true) {
    auto any_updates = false;
    for (auto y = 0; y < height; ++y) {
      for (auto x = 0; x < height; ++x) {
        if (input.at(Point{x, y}) == '.')
          any_updates |= evaluate_square(input, Point(x, y));
      }
    }
    if (!any_updates)
      break;
  }
  return input;
}

auto price(const Input& input) -> size_t {
  auto cost = size_t{};
  for (auto& trace : input) {
    cost += costs.at(trace.second) *
      (1 + trace.first.second + 1000 * trace.first.first);
  }
  return cost;
}

auto debug_print(const Input& input) {
  for (auto y = 0; y < height; ++y) {
    auto line = std::string{};
    for (auto x = 0; x < height; ++x) {
      line.push_back(input.at(Point{x, y}));
    }
    BOOST_LOG_TRIVIAL(debug) << line;
  }
}

struct Walk {
  Point end;
  std::vector<char> possibles;
  size_t walk_length;
};

auto walk(const Input& input) -> Walk {
  auto pos = Point{0, 0};
  auto dir = RIGHT;
  auto walk_length = boost::unordered_flat_set<Point>{};
  while (true) {
    auto next_pos = add(pos, directions.at(dir));
    if (next_pos.first == 0 && next_pos.second == 0) {
#ifdef WALK_DEBUG
      BOOST_LOG_TRIVIAL(debug) << "Complete walk";
#endif
      return {next_pos, {}, walk_length.size()};
    }
    auto next_c = input.at(next_pos);
    if (next_c == '.') {
      pos = next_pos;
      if (walk_length.contains(next_pos))
        throw std::runtime_error{"loop1"};
      walk_length.insert(next_pos);
#ifdef WALK_DEBUG
      BOOST_LOG_TRIVIAL(debug)
        << "Walk ends at: " << pos.first << "," << pos.second;
#endif
      auto start_side = opposite(dir);
      auto rval = std::vector<char>{};
      for (auto side : directions) {
        if (side.first == start_side)
          continue;
        auto adjacent = add(pos, side.second);
        if (!input.contains(adjacent))
          continue;
        auto adjacent_c = input.at(adjacent);
        if (adjacent_c == '.') {
          rval.push_back(shape_with_sides(side.first | start_side));
        } else if (shapes.at(adjacent_c) & opposite(side.first)) {
          return {
            next_pos,
            {shape_with_sides(side.first | start_side)},
            walk_length.size()
          };
        }
      }
      return {next_pos, rval, walk_length.size()};
    } else {
      pos = next_pos;
      auto p_dirs = shapes.at(next_c);
      for (auto side : std::vector{UP, DOWN, LEFT, RIGHT}) {
        if (side == opposite(dir))
          continue;
        if (p_dirs & side) {
          dir = side;
          break;
        }
      }
      if (walk_length.contains(pos)) {
        BOOST_LOG_TRIVIAL(warning) << "Loop " << pos.first << "," << pos.second;
        debug_print(input);
        return {};
      }
      walk_length.insert(pos);
#ifdef WALK_DEBUG
      BOOST_LOG_TRIVIAL(debug)
        << "Walking to " << pos.first << "," << pos.second;
#endif
    }
  }
}

auto dot_count(const Input& input, char test = '.') {
  auto i = size_t{};
  for (auto& e : input)
    if (e.second == test)
      ++i;
  return i;
}

auto part1(const Input& orig_input) {
  return price(repair(orig_input));
}

using Fill = boost::unordered_flat_set<Point>;

auto flood_fill(const Input& input, Point& start) {
  auto fill = Fill{};
  auto added = Fill{};
  added.insert(start);
  while (true) {
    if (added.empty())
      break;
    auto new_added = Fill{};

    for (auto& addee : added) {
      fill.insert(addee);
      for (auto& dir : directions) {
        auto adj = add(addee, dir.second);
        if (!input.contains(adj))
          continue;
        if (input.at(adj) != '.')
          continue;
        if (
          fill.contains(adj) || added.contains(adj) || new_added.contains(adj)
        )
          continue;
        new_added.insert(adj);
      }
    }
    std::swap(added, new_added);
  }
  return fill;
}

auto best = size_t(9999);
auto count = 0;
auto been_before = boost::unordered_flat_set<size_t>{};

auto do_fill(const Input& input) -> std::optional<Input> {
  auto r = repair(input);

  auto p = price(r);
  if (been_before.contains(p))
    return {};
  been_before.insert(p);

  auto dc = dot_count(r);

  auto w = walk(r);
  if (dc == 0) {
    auto desired = input.size() - dot_count(input, '#') - 1;
    BOOST_LOG_TRIVIAL(debug) << "walk " << w.walk_length << " desired "
                             << input.size() - dot_count(input, '#');
    if (w.walk_length == desired)
      return r;
  }

  ++count;
  if (dc < best || count % 10000 == 0) {
    best = std::min(dc, best);
    BOOST_LOG_TRIVIAL(debug)
      << "Best: " << best << " current " << dc << " tested " << count;
    //    debug_print(input);
  }

#if 0
  //  BOOST_LOG_TRIVIAL(debug) << "";
  BOOST_LOG_TRIVIAL(debug) << "Walk to " << w.end.first << "," << w.end.second
                           << " length " << w.walk_length;
  //  debug_print(r);
#endif

  for (auto& p : w.possibles) {
    auto copy = r;
    copy[w.end] = p;
    auto success = do_fill(copy);
    if (success)
      return success;
  }
  return {};
}

auto part2(const Input& orig_input) -> size_t {
  auto input = repair(orig_input);
  while (true) {
    if (dot_count(input) == 0) {
      debug_print(input);
      return price(input);
    }
    auto end = walk(input);
    auto fill = flood_fill(input, end.end);
    //    debug_print(input);
    auto next = do_fill(input);
    BOOST_LOG_TRIVIAL(debug) << "";
    debug_print(next.value());
    return price(next.value());
  }

  return {};
}

}  // namespace

auto main() -> int {
  auto input = read<Input, Parser>("09");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " lines";
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);
}
