#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered/unordered_flat_map_fwd.hpp>
#include <string>

import Read;

namespace {

struct Instruction {
  virtual ~Instruction() = default;
};

using Input = boost::unordered_flat_map<std::string, Instruction>;

struct Parser {
  auto operator()(Input& rval, std::string& line) -> void {}
};

auto part1(const Input& input) {
  return 0;
}

auto part2(const Input& input) {
  return 0;
}

}  // namespace

auto main() -> int {
  auto input = read<Input, Parser>("04");
  BOOST_LOG_TRIVIAL(info) << "Day 1: read " << input.size() << " lines";
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);  // 8124
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);  // 1574
}
