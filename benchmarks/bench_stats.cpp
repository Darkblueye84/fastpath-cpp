#include "fastpath/stats.h"

#include <chrono>
#include <cstdio>
#include <random>
#include <vector>

int main() {
  constexpr size_t N = 5'000'000;
  std::mt19937 rng(42);
  std::uniform_real_distribution<double> dist(0.0, 1.0);
  std::vector<double> values(N);
  for (auto& v : values) v = dist(rng);

  FpStats out{};
  const auto t0 = std::chrono::steady_clock::now();
  fp_compute_stats(values.data(), values.size(), &out);
  const auto t1 = std::chrono::steady_clock::now();
  const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
  std::printf("n=%zu mean=%.6f elapsed_ms=%.3f\n", out.count, out.mean, ms);
  return 0;
}
