#include "myRand.hpp"

TargetEngine &getRandEngine() {
  static TargetEngine gen(std::random_device{}());
  return gen;
}

// min <= result <= max
size_t myRand(size_t min, size_t max) {
  if (min >= max)
    return min;
  std::uniform_int_distribution<size_t> distrib(min, max);
  auto &gen = getRandEngine();
  return distrib(gen);
}

char randSpecSmb() { return specSmb[myRand(0, specSmb.length() - 1)]; }

char randNum() { return '0' + static_cast<char>(myRand(0, 9)); }

char randLet() { return myRand(0, 25) + 'a'; }
