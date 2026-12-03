#include "fastpath/histogram.h"

#include <algorithm>
#include <cmath>

extern "C" int fp_histogram_fill(const double* values, size_t n, double min, double max,
                                 size_t bins, size_t* counts) {
  if (!values || !counts || n == 0 || bins == 0) return -1;
  if (!(max > min)) return -1;
  const double width = (max - min) / static_cast<double>(bins);
  for (size_t i = 0; i < n; ++i) {
    double v = values[i];
    if (std::isnan(v)) return -1;
    v = std::clamp(v, min, max);
    size_t idx = static_cast<size_t>((v - min) / width);
    if (idx >= bins) idx = bins - 1;
    counts[idx] += 1;
  }
  return 0;
}
