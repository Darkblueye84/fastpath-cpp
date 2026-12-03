#include "fastpath/histogram.h"
#include "fastpath/rolling.h"
#include "fastpath/stats.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

static int failures = 0;

static void expect(bool cond, const char* msg) {
  if (!cond) {
    std::cerr << "FAIL: " << msg << "\n";
    ++failures;
  }
}

static void expect_near(double a, double b, double eps, const char* msg) {
  expect(std::fabs(a - b) <= eps, msg);
}

int main() {
  const double values[] = {10.0, 12.5, 7.0, 9.5, 14.0};
  const size_t n = 5;

  FpStats s{};
  expect(fp_compute_stats(values, n, &s) == 0, "stats ok");
  expect(s.count == 5, "count");
  expect_near(s.mean, 10.6, 1e-9, "mean");
  expect_near(s.min, 7.0, 1e-9, "min");
  expect_near(s.max, 14.0, 1e-9, "max");

  double p50 = 0;
  expect(fp_percentile(values, n, 50.0, &p50) == 0, "p50 ok");
  expect_near(p50, 10.0, 1e-9, "p50 value");

  double p100 = 0;
  fp_percentile(values, n, 100.0, &p100);
  expect_near(p100, 14.0, 1e-9, "p100");

  std::vector<double> rolling(n);
  expect(fp_rolling_mean(values, n, 3, rolling.data()) == 0, "rolling ok");
  expect_near(rolling[0], 10.0, 1e-9, "rolling[0]");
  expect_near(rolling[2], (10.0 + 12.5 + 7.0) / 3.0, 1e-9, "rolling[2]");

  std::vector<double> roll_sum(n);
  expect(fp_rolling_sum(values, n, 2, roll_sum.data()) == 0, "rolling_sum ok");
  expect_near(roll_sum[1], 22.5, 1e-9, "rolling_sum[1]");

  size_t counts[4] = {};
  expect(fp_histogram_fill(values, n, 7.0, 14.0, 4, counts) == 0, "hist ok");
  size_t total = 0;
  for (size_t c : counts) total += c;
  expect(total == n, "hist total");

  expect(fp_compute_stats(nullptr, 1, &s) == -1, "null reject");
  expect(fp_percentile(values, n, 120.0, &p50) == -1, "bad percentile");

  if (failures) {
    std::cerr << failures << " failure(s)\n";
    return 1;
  }
  std::cout << "all tests passed\n";
  return 0;
}
