# fastpath-cpp

C++17 shared library for fast numeric helpers — basic stats, nearest-rank
percentiles, rolling windows and fixed-bin histograms — with a stable C ABI for FFI.

Built as a portfolio sample by **Vincenzo Caggiula** (`Darkblueye84`).

## Features

- `fp_compute_stats` — count, mean, min, max, sum
- `fp_percentile` — nearest-rank percentile in `[0, 100]`
- `fp_rolling_mean` / `fp_rolling_sum` — sliding window aggregates
- `fp_histogram_fill` — equal-width histogram
- Python `ctypes` wrapper + CLI + CMake/ctest + GitHub Actions CI

## Build & test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/fastpath_cli "10,12.5,7,9.5,14"
```

## Python demo

```bash
export FASTPATH_LIB=$PWD/build/libfastpath.so
python3 python/demo.py
python3 python/bench.py   # optional micro-bench
```

## Layout

```
include/fastpath/   public C headers
src/                implementations + CLI
python/             ctypes wrapper
tests/              unit tests
benchmarks/         micro-benchmark source
docs/FFI.md         FFI notes
```

## License

MIT
