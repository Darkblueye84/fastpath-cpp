#!/usr/bin/env python3
from fastpath import compute_stats, histogram, percentile, rolling_mean

values = [10, 12.5, 7, 9.5, 14, 11, 8, 13.2]
stats = compute_stats(values)
print("stats", stats)
print("p50", percentile(values, 50))
print("p95", percentile(values, 95))
print("rolling", rolling_mean(values, 3))
print("hist", histogram(values, stats.min, stats.max, 5))
