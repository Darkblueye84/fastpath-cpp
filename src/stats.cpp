#include "fastpath/stats.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

extern "C" int fp_compute_stats(const double* values, size_t n, FpStats* out) {
  if (!values || !out || n == 0) return -1;
  double sum = 0.0;
  double min_v = values[0];
  double max_v = values[0];
  for (size_t i = 0; i < n; ++i) {
    const double v = values[i];
    if (std::isnan(v)) return -1;
    sum += v;
    min_v = std::min(min_v, v);
    max_v = std::max(max_v, v);
  }
  out->count = n;
  out->sum = sum;
  out->mean = sum / static_cast<double>(n);
  out->min = min_v;
  out->max = max_v;
  return 0;
}

extern "C" int fp_percentile(const double* values, size_t n, double percentile, double* out) {
  if (!values || !out || n == 0) return -1;
  if (percentile < 0.0 || percentile > 100.0) return -1;
  std::vector<double> sorted(values, values + n);
  for (double v : sorted) {
    if (std::isnan(v)) return -1;
  }
  std::sort(sorted.begin(), sorted.end());
  if (percentile == 0.0) {
    *out = sorted.front();
    return 0;
  }
  // nearest-rank: rank = ceil(p/100 * N)
  const size_t rank = static_cast<size_t>(std::ceil(percentile / 100.0 * static_cast<double>(n)));
  const size_t idx = std::min(n - 1, rank == 0 ? 0 : rank - 1);
  *out = sorted[idx];
  return 0;
}
