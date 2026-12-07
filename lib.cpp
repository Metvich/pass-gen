#include "lib.hpp"
#include "myRand.hpp"
#include <algorithm>
#include <array>
#include <format>
#include <iostream>
#include <numeric>
#include <ranges>
#include <vector>

void normalizePswConfig(PswConfig &cfg) {
  if (cfg[Len] < 4)
    cfg[Len] = 16;

  const size_t sum = cfg[SpecSmb] + cfg[NumSmb] + cfg[UpLetSmb] + cfg[DownLetSmb];

  if (sum > cfg[Len] || sum == 0) {
    std::cout << "Warning: Len < numSpec + numNum + numUp + numDown. Re-generating...\n";

    std::vector<size_t> range(cfg[Len] - 1);
    std::ranges::iota(range, 0);

    std::array<size_t, PswParam::Count - 2> pos;
    std::ranges::sample(range, pos.begin(), 3, getRandEngine());
    std::ranges::sort(pos);

    cfg[SpecSmb] = pos[0] + 1;
    cfg[NumSmb] = pos[1] - pos[0];
    cfg[UpLetSmb] = pos[2] - pos[1];
    cfg[DownLetSmb] = cfg[Len] - pos[2] - 1;
  } else if (sum < cfg[Len]) {
    size_t space = cfg[Len] - sum;

    std::array<size_t, PswParam::Count - 1> active_index;
    size_t active_count = 0;
    for (size_t i = 1; i <= PswParam::Count - 1; i++) {
      if (cfg[i] != 0)
        active_index[active_count++] = i;
    }

    if (active_count == 1) {
      cfg[active_index[0]] += space;
    } else {
      size_t cuts = active_count - 1;
      std::array<size_t, PswParam::Count - 1> pos = {};

      for (size_t i = 0; i < cuts; i++)
        pos[i] = myRand(0, space);
      std::sort(pos.begin(), pos.begin() + cuts);

      pos[cuts] = space - pos[cuts - 1];
      for (size_t i = cuts - 1; i > 0; --i)
        pos[i] -= pos[i - 1];

      for (size_t i = 0; i < active_count; ++i)
        cfg[active_index[i]] += pos[i];
    }
  }
  std::cout << std::format("Len {}, Spec {}, Num {}, UpLet {}, DownLet {}\n",
      cfg[Len],
      cfg[SpecSmb],
      cfg[NumSmb],
      cfg[UpLetSmb],
      cfg[DownLetSmb]);
}

std::string genPass(const PswConfig &cfg) {
  std::string pass(cfg[PswParam::Len], '\0');

  auto it = pass.begin();
  std::generate_n(it, cfg[PswParam::SpecSmb], randSpecSmb);
  std::generate_n(it, cfg[PswParam::NumSmb], randNum);
  std::generate_n(it, cfg[PswParam::UpLetSmb], []() { return randLet() + 'A' - 'a'; });
  std::generate_n(it, cfg[PswParam::DownLetSmb], randLet);

  std::ranges::shuffle(pass, getRandEngine());
  return pass;
}
