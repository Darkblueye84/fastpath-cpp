#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rolling mean with window w. out must have length n.
 * For i < w-1 the window is partial (uses available samples). */
int fp_rolling_mean(const double* values, size_t n, size_t window, double* out);

/* Rolling sum with window w. */
int fp_rolling_sum(const double* values, size_t n, size_t window, double* out);

#ifdef __cplusplus
}
#endif
