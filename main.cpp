#include "lib.hpp"
#include <array>
#include <charconv>
#include <cstddef>
#include <format>
#include <iostream>
#include <limits>
#include <optional>
#include <string_view>

std::optional<size_t> parseSizeT(const char *arg) {
  if (!arg)
    return std::nullopt;
  std::string_view str(arg);

  size_t res = 0;
  auto [ptr, error] = std::from_chars(str.data(), str.data() + str.size(), res);
  if (error == std::errc{} && ptr == (str.data() + str.size())) {
    return res;
  }
  return std::nullopt;
}

auto parseOrLog(int index, const char *arg) {
  auto res = parseSizeT(arg);
  if (!res) {
    std::cout << std::format("Incorrect argument {}: '{}'\n", index, arg);
  }
  return res;
}

int main(int argc, char *argv[]) {
  if (argc == 1) {
    std::cout << "pass-gen {Num psw} {Len} {Num spec} {Num num} {Num upLet} {Num downLet}\n"
              << "{Len} {Num spec} {Num num} {Num upLet} {Num downLet} - optionally\n";
    return 0;
  }
  if (argc > 7) {
    std::cout << "Arguments is too much (max: 6)\n";
    return 1;
  }
  auto numPsw = parseOrLog(1, argv[1]);
  if (!numPsw)
    return 1;

  std::array<size_t, 5> args = {0, std::numeric_limits<size_t>::max(), 0, 0, 0};
  for (int i = 2; i < argc; i++) {
    auto res = parseOrLog(i, argv[i]);
    if (!res)
      return 1;
    args[i - 2] = *res;
  }

  CfgPsw cfg(args[0], args[1], args[2], args[3], args[4]);
  for (size_t i = 0; i < *numPsw; i++)
    std::cout << genPass(cfg) << '\n';

  return 0;
}
