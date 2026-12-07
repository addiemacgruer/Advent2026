#include <z3++.h>
#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_set.hpp>
#include <memory>
#include <stdexcept>
#include <string>

import Read;

namespace {

using Point = std::pair<int, int>;
struct Instruction;
using Input = std::vector<std::unique_ptr<Instruction>>;

auto map = boost::unordered_flat_map<std::string, Point>{};

auto z3context = z3::context{};
auto opt = z3::solver{z3context};
auto symbols = boost::unordered_flat_map<std::string, z3::expr>{};

auto get(const std::string& name) -> z3::expr& {
  if (!symbols.contains(name)) {
    auto ex = z3context.real_const(name.c_str());
    symbols.insert({name, std::move(ex)});
  }
  return symbols.at(name);
}

struct Instruction {
  std::string token;

  Instruction(std::string _token) : token{std::move(_token)} {}
  virtual ~Instruction() = default;

  virtual auto create_z3() -> void = 0;
};

struct At : public Instruction {
  int x, y;
  At(std::string _token, int _x, int _y)
      : Instruction{std::move(_token)}, x{_x}, y{_y} {}

  auto create_z3() -> void override {
    auto tokenx = get(token + "x");
    auto tokeny = get(token + "y");
    opt.add(tokenx == x);
    opt.add(tokeny == y);
  }
};

struct From : public Instruction {
  int dx, dy;
  std::string target;

  From(std::string _token, int _dx, int _dy, std::string _target)
      : Instruction{std::move(_token)},
        dx{_dx},
        dy{_dy},
        target{std::move(_target)} {}

  auto create_z3() -> void override {
    auto tokenx = get(token + "x");
    auto tokeny = get(token + "y");
    auto targetx = get(target + "x");
    auto targety = get(target + "y");
    opt.add(tokenx == targetx + dx);
    opt.add(tokeny == targety + dy);
  }
};

struct Between : public Instruction {
  std::string a, b;

  Between(std::string _token, std::string _a, std::string _b)
      : Instruction{std::move(_token)}, a{std::move(_a)}, b{std::move(_b)} {}

  auto create_z3() -> void override {
    auto tokenx = get(token + "x");
    auto tokeny = get(token + "y");
    auto ax = get(a + "x");
    auto ay = get(a + "y");
    auto bx = get(b + "x");
    auto by = get(b + "y");
    opt.add(tokenx == (ax + bx) / 2);
    opt.add(tokeny == (ay + by) / 2);
  }
};

struct Parser {
  auto operator()(Input& rval, std::string& line) -> void {
    auto token = line.substr(0, line.find(' '));
    if (auto p = line.find(" at "); p != std::string::npos) {
      auto comma = line.find(',');
      auto x = std::stoi(line.substr(p + 4, comma - p - 4));
      auto y = std::stoi(line.substr(comma + 1));
      rval.push_back(std::make_unique<At>(token, x, y));
    } else if (auto p = line.find(" from "); p != std::string::npos) {
      auto is = line.find(" is ");
      auto comma = line.find(',');
      auto x = std::stoi(line.substr(is + 4, comma - is - 4));
      auto y = std::stoi(line.substr(comma + 1, p - comma - 1));
      auto target = line.substr(p + 6);
      rval.push_back(std::make_unique<From>(token, x, y, std::move(target)));
    } else if (auto p = line.find(" between "); p != std::string::npos) {
      auto an = line.find(" and ");
      auto a = line.substr(p + 9, an - p - 9);
      auto b = line.substr(an + 5);
      rval.push_back(
        std::make_unique<Between>(token, std::move(a), std::move(b))
      );
    } else {
      throw std::runtime_error{"line?"};
    }
  }
};

auto cheat = boost::unordered_flat_map<std::string, int>{};

auto resolve_input(Input& input) {
  for (auto& entry : input)
    entry->create_z3();
  if (!opt.check())
    throw std::runtime_error{"didn't solve"};
  auto model = opt.get_model();
  for (auto i = size_t{}; i < model.size(); ++i)
    cheat[model[i].name().str()] = model.get_const_interp(model[i]).as_int64();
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
  resolve_input(input);
  BOOST_LOG_TRIVIAL(info) << "1: " << part1();
  BOOST_LOG_TRIVIAL(info) << "2: " << part2();
}
