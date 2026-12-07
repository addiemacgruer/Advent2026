#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_set.hpp>
#include <memory>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

import Read;

namespace {

using Value = int32_t;

struct Button {
  virtual ~Button() = default;
  virtual auto push(Value) -> Value = 0;
};

struct AddButton : public Button {
  int value;

  AddButton(int v) : value{v} {}
  auto push(Value a) -> Value override {
    if (a >= 1000)
      return a;
    return a * 10 + value;
  }
};

struct TimesButton : public Button {
  int value;

  TimesButton(int v) : value{v} {}
  auto push(Value a) -> Value override {
    auto rval = a * value;
    return rval >= 10000 ? a : rval;
  }
};

struct DivideButton : public Button {
  int value;

  DivideButton(int v) : value{v} {}
  auto push(Value a) -> Value override { return a / value; }
};

struct ChangeButton : public Button {
  char first, second;

  ChangeButton(char f, char s) : first{f}, second{s} {}
  auto push(Value a) -> Value override {
    auto rval = std::string{};
    for (char c : std::to_string(a))
      rval.push_back(c == first ? second : c);
    return std::stoi(rval);
  }
};

struct OctalButton : public Button {
  auto push(Value a) -> Value override {
    auto octal = std::ostringstream{};
    octal << std::oct << a;
    auto rval = std::stoi(octal.str());
    return rval >= 10000 ? a : rval;
  }
};

struct BackSpace : public Button {
  auto push(Value a) -> Value override { return a / 10; }
};

using ButtonList = std::vector<std::unique_ptr<Button>>;
using Results = boost::unordered_flat_set<Value>;

auto do_pushes(
  Results& results,
  const ButtonList& buttons,
  Value input,
  int remaining
) -> void {
  results.insert(input);
  if (remaining > 0)
    for (auto& button : buttons)
      do_pushes(results, buttons, button->push(input), remaining - 1);
}

auto part1(const ButtonList& buttons) {
  auto results = Results{10000};
  do_pushes(results, buttons, Value{}, 3);
  return std::accumulate(results.begin(), results.end(), Value{});
}

auto do_pushes2(Results& results, const ButtonList& buttons, Value input)
  -> void {
  auto [pos, ins] = results.insert(input);
  if (!ins)
    return;
  for (auto& button : buttons)
    do_pushes2(results, buttons, button->push(input));
}

auto part2(const ButtonList& buttons) {
  auto results = Results{10000};
  do_pushes2(results, buttons, 0);
  return std::accumulate(results.begin(), results.end(), Value{});
}

}  // namespace

auto main() -> int {
  auto input = ButtonList{};
#ifdef CODE_PARSING_OF_SHAME
  input.emplace_back(new AddButton{9});
  input.emplace_back(new TimesButton{9});
  input.emplace_back(new DivideButton{2});
  input.emplace_back(new ChangeButton{'1', '9'});
  input.emplace_back(new OctalButton());
  input.emplace_back(new BackSpace{});
#else
  input.emplace_back(new AddButton{6});
  input.emplace_back(new OctalButton());
  input.emplace_back(new TimesButton{5});
  input.emplace_back(new ChangeButton{'0', '3'});
  input.emplace_back(new ChangeButton{'1', '9'});
  input.emplace_back(new TimesButton{9});
  input.emplace_back(new BackSpace{});
  input.emplace_back(new DivideButton{2});
  input.emplace_back(new AddButton{9});
#endif
  BOOST_LOG_TRIVIAL(info) << "Buttons: " << input.size();
  BOOST_LOG_TRIVIAL(info) << "1: " << part1(input);
  BOOST_LOG_TRIVIAL(info) << "2: " << part2(input);
}
