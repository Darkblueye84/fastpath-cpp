#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FpStats {
  size_t count;
  double mean;
  double min;
  double max;
  double sum;
} FpStats;

/* Compute basic stats. Returns 0 on success, -1 if n==0 or values==NULL. */
int fp_compute_stats(const double* values, size_t n, FpStats* out);

/* Nearest-rank percentile in [0,100]. Writes result to *out. */
int fp_percentile(const double* values, size_t n, double percentile, double* out);

#ifdef __cplusplus
}
#endif
