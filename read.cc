module;

#include <boost/log/trivial.hpp>
#include <boost/unordered/unordered_flat_map.hpp>
#include <fstream>
#include <stdexcept>
#include <string>

export module Read;

export template <class RType, class T>
auto read(const std::string& day) -> RType {
  auto ih = std::ifstream{day + ".txt"};
  if (!ih)
    throw std::runtime_error{"input?"};

  auto rval = RType{};
  auto consumer = T{};

  auto line = std::string{};
  while (std::getline(ih, line))
    consumer(rval, line);

  return rval;
}

export template <class Key, class Value>
struct Memoised {
  using Function = std::function<Value(Key)>;

  Function function;
  boost::unordered_flat_map<Key, Value> cache{};
  size_t hits{};

  Memoised(Function _function) : function{std::move(_function)} {}

  ~Memoised() {
    BOOST_LOG_TRIVIAL(debug)
      << "Cache size: " << cache.size() << " hits " << hits;
  }

  auto operator()(const Key& key) -> Value& {
    if (auto f = cache.find(key); f != cache.end()) {
      ++hits;
      return f->second;
    }
    auto [pos, ins] = cache.insert({key, function(key)});
    return pos->second;
  };
};
