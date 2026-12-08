#include <z3++.h>
#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>
#include <stdexcept>
#include <string>

import Read;

namespace {

using Input = std::string;

auto z3context = z3::context{};
auto solver = z3::solver{z3context};
auto symbols = boost::unordered_flat_map<std::string, z3::expr>{};

auto get(const std::string& name) -> z3::expr& {
  if (auto f = symbols.find(name); f != symbols.end())
    return f->second;
  auto ex = z3context.real_const(name.c_str());
  auto [pos, ins] = symbols.insert({name, std::move(ex)});
  return pos->second;
}

struct Parser {
  auto operator()(Input&, std::string& line) -> void {
    auto token = line.substr(0, line.find(' '));
    if (auto p = line.find(" at "); p != std::string::npos) {
      auto comma = line.find(',');
      auto x = std::stoi(line.substr(p + 4, comma - p - 4));
      auto y = std::stoi(line.substr(comma + 1));
      auto tokenx = get(token + "x");
      auto tokeny = get(token + "y");
      solver.add(tokenx == x);
      solver.add(tokeny == y);
    } else if (auto p = line.find(" from "); p != std::string::npos) {
      auto is = line.find(" is ");
      auto comma = line.find(',');
      auto x = std::stoi(line.substr(is + 4, comma - is - 4));
      auto y = std::stoi(line.substr(comma + 1, p - comma - 1));
      auto target = line.substr(p + 6);
      auto tokenx = get(token + "x");
      auto tokeny = get(token + "y");
      auto targetx = get(target + "x");
      auto targety = get(target + "y");
      solver.add(tokenx == targetx + x);
      solver.add(tokeny == targety + y);
    } else if (auto p = line.find(" between "); p != std::string::npos) {
      auto an = line.find(" and ");
      auto a = line.substr(p + 9, an - p - 9);
      auto b = line.substr(an + 5);
      auto tokenx = get(token + "x");
      auto tokeny = get(token + "y");
      auto ax = get(a + "x");
      auto ay = get(a + "y");
      auto bx = get(b + "x");
      auto by = get(b + "y");
      solver.add(tokenx * 2 == (ax + bx));
      solver.add(tokeny * 2 == (ay + by));
    } else {
      throw std::runtime_error{"line?"};
    }
  }
};

auto cheat = boost::unordered_flat_map<std::string, int>{};

auto resolve_input() {
  if (!solver.check())
    throw std::runtime_error{"didn't solve"};
  auto model = solver.get_model();
  for (auto i = size_t{}; i < model.size(); ++i) {
    cheat[model[i].name().str()] = model.get_const_interp(model[i]).as_int64();
#if 0
    BOOST_LOG_TRIVIAL(debug) << model[i].name() << " = "
                             << model.get_const_interp(model[i]).as_double();
#endif
  }
}

auto part1() {
  return std::to_string(cheat["SHOVELx"]) + "," +
    std::to_string(cheat["SHOVELy"]);
}

auto part2() {
  return std::to_string(cheat["Xx"]) + "," + std::to_string(cheat["Xy"]);
}

}  // namespace

auto main() -> int {
  auto input = read<Input, Parser>("07");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " lines";
  resolve_input();
  BOOST_LOG_TRIVIAL(info) << "1: " << part1();
  BOOST_LOG_TRIVIAL(info) << "2: " << part2();
}
