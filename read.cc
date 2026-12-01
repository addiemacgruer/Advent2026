module;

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

module : private;
