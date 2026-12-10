#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_map_fwd.hpp>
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
      if (!input.contains(Point{x, y}))
        line.push_back(' ');
      else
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

auto flood_fill(const Input& input, const Point& start) {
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

auto generate_groups(const Input& input) {
  auto dots = Fill{};
  for (auto& e : input)
    if (e.second == '.')
      dots.insert(e.first);
  auto groups = std::vector<Fill>{};
  while (!dots.empty()) {
    auto& start = *dots.begin();
    auto group = flood_fill(input, start);
    for (auto& g : group)
      dots.erase(g);
    groups.push_back(std::move(group));
  }
  return groups;
}

auto patch_fits(const Input& input, const Input& current) {
  return false;
}

auto fits(
  char token,
  const Point& point,
  const Input& input,
  const Input& current
) {
  auto my_sides = shapes.at(token);
  for (auto& direction : directions) {
    auto adj = add(point, direction.second);
    bool i_connect = my_sides & direction.first;
    if (!input.contains(adj) && i_connect)
      return false;
    if (!input.contains(adj))
      continue;
    auto test = current.contains(adj) ? current.at(adj) : input.at(adj);
    if (test == '.')
      continue;

    bool they_connect = shapes.at(test) & opposite(direction.first);
    if (i_connect && they_connect)
      continue;
    if (!i_connect && !they_connect)
      continue;
    return false;
  }
  return true;
}

auto generate_patch(
  const Input& input,
  boost::unordered_flat_map<size_t, Input>& patches,
  Input current,
  Fill remaining
) {
  if (remaining.empty()) {
    //    debug_print(current);
    auto key = price(current);
    patches.insert({key, std::move(current)});
    return;
  }

  auto element = *remaining.begin();
  remaining.erase(element);
  for (auto& token : std::vector<char>{'-', '|', 'F', '7', 'L', 'J'}) {
    if (!fits(token, element, input, current))
      continue;
    auto c_copy = current;
    c_copy.insert({element, token});
    generate_patch(input, patches, c_copy, remaining);
  }
}

auto generate_patches(const Input& input, const std::vector<Fill>& fills) {
  auto patches = std::vector<std::vector<Input>>{};
  auto possibilities = size_t{1};
  for (auto i = 0; i < fills.size(); ++i) {
    auto patch = boost::unordered_flat_map<size_t, Input>{};
    generate_patch(input, patch, Input{}, fills.at(i));
    BOOST_LOG_TRIVIAL(debug)
      << i << " size " << fills.at(i).size() << " possible: " << patch.size();
    if (patch.size() == 0)
      throw std::runtime_error("failed");
    possibilities *= patch.size();
    auto lin_patch = std::vector<Input>{};
    for (auto& entry : patch)
      lin_patch.push_back(entry.second);
    patches.push_back(std::move(lin_patch));
  }
  BOOST_LOG_TRIVIAL(debug) << "There are " << possibilities << " possibilities";
  return patches;
}

auto desired = -1;
auto best = 0;
auto count = 0;

auto evaluate_patches(
  const Input& input,
  const std::vector<std::vector<Input>>& patches,
  size_t offset = 0
) -> std::optional<Input> {
  if (offset >= patches.size()) {
    ++count;
    if (count % 1000 == 0)
      BOOST_LOG_TRIVIAL(debug) << "Count: " << count;
    auto w = walk(input);
    if (w.walk_length > best) {
      best = w.walk_length;
      BOOST_LOG_TRIVIAL(debug) << "New best: " << best << " @ " << count;
    }
    if (w.walk_length == desired) {
      BOOST_LOG_TRIVIAL(debug) << "Solution @ " << count;
      return {input};
    }
    //    BOOST_LOG_TRIVIAL(debug) << "No: " << w.walk_length;
    return {};
  }
  for (auto& patch : patches.at(offset)) {
    auto i_copy = input;
    for (auto& e : patch)
      i_copy[e.first] = e.second;
    auto success = evaluate_patches(i_copy, patches, offset + 1);
    if (success)
      return success;
  }
  return {};
}

auto part2(const Input& orig_input) {
  auto input = repair(orig_input);
  desired = input.size() - dot_count(input, '#') - 1;
  auto groups = generate_groups(input);
  auto patches = generate_patches(input, groups);

  auto success = evaluate_patches(input, patches).value();
  debug_print(success);
  return price(success);
}

}  // namespace

auto main() -> int {
  auto input = read<Input, Parser>("09");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " lines";
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);
}
