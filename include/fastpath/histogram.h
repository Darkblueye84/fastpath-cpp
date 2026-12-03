#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FpHistogram {
  size_t bins;
  double min;
  double max;
  size_t* counts; /* length == bins; owned by caller */
} FpHistogram;

/* Fill histogram counts for values in [min,max] into `bins` equal-width bins.
 * Values outside the range are clamped into edge bins.
 * counts must be preallocated with length bins and zeroed by the caller. */
int fp_histogram_fill(const double* values, size_t n, double min, double max,
                      size_t bins, size_t* counts);

#ifdef __cplusplus
}
#endif
