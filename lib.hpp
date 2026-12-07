#pragma once
#include <cstddef>
#include <string>

enum PswParam : size_t {
  Len = 0,
  SpecSmb,
  NumSmb,
  UpLetSmb,
  DownLetSmb,
  Count
};
using PswConfig = std::array<size_t, PswParam::Count>;

void normalizePswConfig(PswConfig &cfg);

std::string genPass(const PswConfig &cfg);
