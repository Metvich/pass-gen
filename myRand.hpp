#pragma once
#include <limits>
#include <random>
#include <string_view>
#include <cstddef>

constexpr std::string_view specSmb = "!@#$%^&*_-+=";

using TargetEngine = std::mt19937;
TargetEngine &getRandEngine();
size_t myRand(size_t min = 0, size_t max = std::numeric_limits<size_t>::max());
char randSpecSmb();
char randNum();
char randLet();
