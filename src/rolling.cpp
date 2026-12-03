#include "fastpath/rolling.h"

#include <cmath>

extern "C" int fp_rolling_mean(const double* values, size_t n, size_t window, double* out) {
  if (!values || !out || n == 0 || window == 0) return -1;
  double sum = 0.0;
  for (size_t i = 0; i < n; ++i) {
    if (std::isnan(values[i])) return -1;
    sum += values[i];
    if (i >= window) sum -= values[i - window];
    const size_t count = i + 1 < window ? i + 1 : window;
    out[i] = sum / static_cast<double>(count);
  }
  return 0;
}

extern "C" int fp_rolling_sum(const double* values, size_t n, size_t window, double* out) {
  if (!values || !out || n == 0 || window == 0) return -1;
  double sum = 0.0;
  for (size_t i = 0; i < n; ++i) {
    if (std::isnan(values[i])) return -1;
    sum += values[i];
    if (i >= window) sum -= values[i - window];
    out[i] = sum;
  }
  return 0;
}
