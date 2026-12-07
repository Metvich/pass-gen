#pragma once
#include <cstddef>
#include <string>

struct CfgPsw {
  size_t length;
  size_t numSpecSmb;
  size_t numNum;
  size_t numUpLet;

  CfgPsw(size_t len, size_t numSpecSmb, size_t numNum, size_t numUpLet, size_t numDownLet);
  CfgPsw() = delete;
  CfgPsw(const CfgPsw &) = delete;
  CfgPsw(CfgPsw &&) = delete;
  CfgPsw &operator=(const CfgPsw &) = delete;
  CfgPsw &operator=(CfgPsw &&) = delete;
};

std::string genPass(const CfgPsw &cfg);
