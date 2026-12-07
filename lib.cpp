#include "lib.hpp"
#include "myRand.hpp"
#include <algorithm>
#include <array>
#include <format>
#include <iostream>

CfgPsw::CfgPsw(size_t len, size_t numSpecSmb, size_t numNum, size_t numUpLet, size_t numDownLet) {
  this->length = len < 4 ? 16 : len;
  const bool invalid_sum = numSpecSmb > this->length || numNum > this->length - numSpecSmb ||
      numUpLet > this->length - numSpecSmb - numNum ||
      numDownLet > this->length - numSpecSmb - numNum - numUpLet;

  if (invalid_sum) {
    std::cout << "Len < numSpec + numNum + numUp + numDown\n";

    std::array<size_t, 3> pos = {};
    pos.front() = myRand(0, this->length - 2);
    for (auto it = pos.begin() + 1; it != pos.end();) {
      *it = myRand(0, this->length - 2);
      auto it2 = std::find(pos.begin(), it, *it);
      if (it2 == it)
        ++it;
    }
    std::sort(pos.begin(), pos.end());

    this->numSpecSmb = pos[0] + 1;
    this->numNum = pos[1] - pos[0];
    this->numUpLet = pos[2] - pos[1];

  } else {
    this->numSpecSmb = numSpecSmb;
    this->numNum = numNum;
    this->numUpLet = numUpLet;
  }
  std::cout << std::format("Len {}, Spec {}, Num {}, UpLet {}, DownLet {}\n",
      this->length,
      this->numSpecSmb,
      this->numNum,
      this->numUpLet,
      this->length - (this->numSpecSmb + this->numNum + this->numUpLet));
}

std::string genPass(const CfgPsw &cfg) {
  std::string pass(cfg.length, '\0');

  auto it = pass.begin();
  std::generate(it, it + cfg.numSpecSmb, randSpecSmb);
  it += cfg.numSpecSmb;

  std::generate(it, it + cfg.numNum, randNum);
  it += cfg.numNum;

  std::generate(it, it + cfg.numUpLet, []() { return randLet() + 'A' - 'a'; });
  it += cfg.numUpLet;

  std::generate(it, pass.end(), randLet);

  std::shuffle(pass.begin(), pass.end(), getRandEngine());
  return pass;
}
