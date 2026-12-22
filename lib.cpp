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
  // Минимальная длина пароля 4
  if (cfg[Len] < 4)
    cfg[Len] = 16;

  // Проверка на некорректность введенных параметров,
  // с учётом того, что могут ввести очень большое число
  const bool invalid_sum = cfg[SpecSmb] > cfg[Len] || cfg[NumSmb] > cfg[Len] - cfg[SpecSmb] ||
      cfg[UpLetSmb] > cfg[Len] - cfg[SpecSmb] - cfg[NumSmb] ||
      cfg[DownLetSmb] > cfg[Len] - cfg[SpecSmb] - cfg[NumSmb] - cfg[UpLetSmb];

  // Просто сумма параметров кроме длины
  const size_t sum = cfg[SpecSmb] + cfg[NumSmb] + cfg[UpLetSmb] + cfg[DownLetSmb];

  // Определяем ситуацию:
  // 1) Сумма параметров без длины больше длины
  // 2) Сумма параметров без длины меньше длины
  // 3) Ввод корректный
  if (invalid_sum || sum == 0) {
    if (invalid_sum)
      std::cout << "\nWarning: Len < numSpec + numNum + numUp + numDown. Re-generating...\n";
    else
      std::cout << "\nWarning: Spec 0, Num 0, UpLet 0, DownLet 0. Re-generating...\n";

    // Создаём массив, который заполнится числами от 0 до длины-1, т. е. индексами символов
    std::vector<size_t> range(cfg[Len] - 1);
    std::ranges::iota(range, 0);

    // Выборка уникальных индексов символов для разбиения на интервалы
    std::array<size_t, PswParam::Count - 2> pos;
    std::ranges::sample(range, pos.begin(), PswParam::Count - 2, getRandEngine());
    std::ranges::sort(pos);

    // Подсчёт длин интервалов
    cfg[SpecSmb] = pos[0] + 1;
    cfg[NumSmb] = pos[1] - pos[0];
    cfg[UpLetSmb] = pos[2] - pos[1];
    cfg[DownLetSmb] = cfg[Len] - pos[2] - 1;

  } else if (sum < cfg[Len]) {
    // Свободное место
    size_t space = cfg[Len] - sum;

    std::array<size_t, PswParam::Count - 1> active_index; // Используемые типы символов
    size_t active_count = 0;                              // Кол-во параметров, неравных 0
    for (size_t i = 1; i <= PswParam::Count - 1; i++) {
      if (cfg[i] != 0)
        active_index[active_count++] = i;
    }

    // Если используем один тип, то всё свободное место ему, иначе распределяем случайно
    if (active_count == 1) {
      cfg[active_index[0]] += space;
    } else {
      size_t cuts = active_count - 1;                   // Кол-во разрезов свободного места
      std::array<size_t, PswParam::Count - 1> pos = {}; // Вспомогательный массив

      // Выбираем места разреза свободного места, могут быть в одном индексе
      for (size_t i = 0; i < cuts; i++)
        pos[i] = myRand(0, space);
      std::ranges::sort(pos | std::ranges::views::take(cuts));

      // Подсчёт длин полученных интервалов
      pos[cuts] = space - pos[cuts - 1];
      for (size_t i = cuts - 1; i > 0; --i)
        pos[i] -= pos[i - 1];

      // Распределение свободного места
      for (size_t i = 0; i < active_count; ++i)
        cfg[active_index[i]] += pos[i];
    }
  }
  std::cout << std::format("Len {}, Spec {}, Num {}, UpLet {}, DownLet {}\n\n",
      cfg[Len],
      cfg[SpecSmb],
      cfg[NumSmb],
      cfg[UpLetSmb],
      cfg[DownLetSmb]);
}

std::string genPass(const PswConfig &cfg) {
  std::string pass(cfg[PswParam::Len], '\0');

  auto it = pass.begin();
  it = std::generate_n(it, cfg[PswParam::SpecSmb], randSpecSmb);
  it = std::generate_n(it, cfg[PswParam::NumSmb], randNum);
  it = std::generate_n(it, cfg[PswParam::UpLetSmb], []() { return randLet() + 'A' - 'a'; });
  it = std::generate_n(it, cfg[PswParam::DownLetSmb], randLet);

  std::ranges::shuffle(pass, getRandEngine());
  return pass;
}
