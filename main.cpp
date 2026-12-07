#include "lib.hpp"
#include <array>
#include <charconv>
#include <cstddef>
#include <format>
#include <iostream>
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

  std::span<char *> args(argv, static_cast<size_t>(argc));
  if (args.size() == 1) {
    std::cout << "\npass-gen {Num psw} {Len} {Num spec} {Num num} {Num upLet} {Num downLet}\n"
              << "optionally ------> {Len} {Num spec} {Num num} {Num upLet} {Num downLet}\n\n"
              << "if (Len > sum of params)          => distributed among non-zero types\n"
              << "if (Len < sum of params || all 0) => re-generating\n\n";
    return 0;
  }
  if (args.size() > PswParam::Count + 2) {
    std::cout << std::format("Arguments is too much (max: {})\n", PswParam::Count + 1);
    return 1;
  }
  auto numPsw = parseOrLog(1, args[1]);
  if (!numPsw)
    return 1;

  PswConfig cfg = {0, 0, 0, 0, 0};
  for (size_t i = 2; i < args.size(); i++) {
    auto res = parseOrLog(i, args[i]);
    if (!res)
      return 1;
    cfg[i - 2] = *res;
  }

  normalizePswConfig(cfg);

  for (size_t i = 0; i < *numPsw; i++)
    std::cout << genPass(cfg) << '\n';
  std::cout << '\n';

  return 0;
}
