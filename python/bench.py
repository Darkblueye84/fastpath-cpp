#!/usr/bin/env python3
"""Tiny micro-benchmark: native vs pure Python mean."""
import random
import time

from fastpath import compute_stats

N = 2_000_000
values = [random.random() for _ in range(N)]


def py_mean(xs):
    return sum(xs) / len(xs)


t0 = time.perf_counter()
_ = py_mean(values)
t_py = time.perf_counter() - t0

t0 = time.perf_counter()
_ = compute_stats(values)
t_cpp = time.perf_counter() - t0

print(f"python_mean  {t_py:.4f}s")
print(f"fastpath     {t_cpp:.4f}s")
print(f"speedup      {t_py / t_cpp:.2f}x")
