#include "fastpath/histogram.h"
#include "fastpath/rolling.h"
#include "fastpath/stats.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

static void usage(const char* argv0) {
  std::fprintf(stderr, "Usage: %s <comma-separated-doubles>\n", argv0);
}

int main(int argc, char** argv) {
  if (argc < 2) {
    usage(argv[0]);
    return 1;
  }
  std::vector<double> values;
  char* cursor = argv[1];
  while (*cursor) {
    char* end = nullptr;
    const double v = std::strtod(cursor, &end);
    if (end == cursor) break;
    values.push_back(v);
    cursor = (*end == ',') ? end + 1 : end;
  }
  if (values.empty()) {
    usage(argv[0]);
    return 1;
  }

  FpStats stats{};
  if (fp_compute_stats(values.data(), values.size(), &stats) != 0) return 2;
  double p50 = 0, p95 = 0;
  fp_percentile(values.data(), values.size(), 50.0, &p50);
  fp_percentile(values.data(), values.size(), 95.0, &p95);

  std::vector<double> rolling(values.size());
  fp_rolling_mean(values.data(), values.size(), 3, rolling.data());

  constexpr size_t BINS = 5;
  size_t counts[BINS] = {};
  fp_histogram_fill(values.data(), values.size(), stats.min, stats.max, BINS, counts);

  std::printf("count=%zu mean=%.4f min=%.4f max=%.4f p50=%.4f p95=%.4f\n", stats.count, stats.mean,
              stats.min, stats.max, p50, p95);
  std::printf("rolling_mean_w3=");
  for (size_t i = 0; i < rolling.size(); ++i) {
    std::printf("%s%.4f", i ? "," : "", rolling[i]);
  }
  std::printf("\nhistogram=");
  for (size_t i = 0; i < BINS; ++i) {
    std::printf("%s%zu", i ? "," : "", counts[i]);
  }
  std::printf("\n");
  return 0;
}
