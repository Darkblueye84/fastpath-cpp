# FFI notes

`libfastpath` exposes a plain C ABI (`extern "C"`) so it can be loaded from Python,
Go, Rust, or any language with C interop.

## Symbols

| Symbol | Purpose |
|--------|---------|
| `fp_compute_stats` | count / mean / min / max / sum |
| `fp_percentile` | nearest-rank percentile |
| `fp_rolling_mean` / `fp_rolling_sum` | sliding window |
| `fp_histogram_fill` | fixed-bin histogram |

## Python

```bash
cmake -S . -B build && cmake --build build
export FASTPATH_LIB=$PWD/build/libfastpath.so
python3 python/demo.py
```

The wrapper lives in `python/fastpath.py` and uses `ctypes`.
