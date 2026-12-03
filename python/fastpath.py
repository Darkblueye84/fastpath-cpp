"""ctypes wrapper around libfastpath.so"""
from __future__ import annotations

import ctypes
import os
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, List, Sequence


def _load() -> ctypes.CDLL:
    env = os.environ.get("FASTPATH_LIB")
    candidates = []
    if env:
        candidates.append(Path(env))
    root = Path(__file__).resolve().parents[1]
    candidates.extend(
        [
            root / "build" / "libfastpath.so",
            root / "build" / "libfastpath.dylib",
            Path("/usr/local/lib/libfastpath.so"),
        ]
    )
    for path in candidates:
        if path.exists():
            return ctypes.CDLL(str(path))
    raise FileNotFoundError(
        "libfastpath not found — build with cmake or set FASTPATH_LIB"
    )


class _FpStats(ctypes.Structure):
    _fields_ = [
        ("count", ctypes.c_size_t),
        ("mean", ctypes.c_double),
        ("min", ctypes.c_double),
        ("max", ctypes.c_double),
        ("sum", ctypes.c_double),
    ]


@dataclass(frozen=True)
class Stats:
    count: int
    mean: float
    min: float
    max: float
    sum: float


_lib = None


def _lib_loaded() -> ctypes.CDLL:
    global _lib
    if _lib is None:
        _lib = _load()
        _lib.fp_compute_stats.argtypes = [
            ctypes.POINTER(ctypes.c_double),
            ctypes.c_size_t,
            ctypes.POINTER(_FpStats),
        ]
        _lib.fp_compute_stats.restype = ctypes.c_int
        _lib.fp_percentile.argtypes = [
            ctypes.POINTER(ctypes.c_double),
            ctypes.c_size_t,
            ctypes.c_double,
            ctypes.POINTER(ctypes.c_double),
        ]
        _lib.fp_percentile.restype = ctypes.c_int
        _lib.fp_rolling_mean.argtypes = [
            ctypes.POINTER(ctypes.c_double),
            ctypes.c_size_t,
            ctypes.c_size_t,
            ctypes.POINTER(ctypes.c_double),
        ]
        _lib.fp_rolling_mean.restype = ctypes.c_int
        _lib.fp_rolling_sum.argtypes = [
            ctypes.POINTER(ctypes.c_double),
            ctypes.c_size_t,
            ctypes.c_size_t,
            ctypes.POINTER(ctypes.c_double),
        ]
        _lib.fp_rolling_sum.restype = ctypes.c_int
        _lib.fp_histogram_fill.argtypes = [
            ctypes.POINTER(ctypes.c_double),
            ctypes.c_size_t,
            ctypes.c_double,
            ctypes.c_double,
            ctypes.c_size_t,
            ctypes.POINTER(ctypes.c_size_t),
        ]
        _lib.fp_histogram_fill.restype = ctypes.c_int
    return _lib


def _as_array(values: Sequence[float]):
    arr = (ctypes.c_double * len(values))(*values)
    return arr, len(values)


def compute_stats(values: Sequence[float]) -> Stats:
    lib = _lib_loaded()
    arr, n = _as_array(values)
    out = _FpStats()
    if lib.fp_compute_stats(arr, n, ctypes.byref(out)) != 0:
        raise ValueError("fp_compute_stats failed")
    return Stats(out.count, out.mean, out.min, out.max, out.sum)


def percentile(values: Sequence[float], p: float) -> float:
    lib = _lib_loaded()
    arr, n = _as_array(values)
    out = ctypes.c_double()
    if lib.fp_percentile(arr, n, float(p), ctypes.byref(out)) != 0:
        raise ValueError("fp_percentile failed")
    return float(out.value)


def rolling_mean(values: Sequence[float], window: int) -> List[float]:
    lib = _lib_loaded()
    arr, n = _as_array(values)
    out = (ctypes.c_double * n)()
    if lib.fp_rolling_mean(arr, n, int(window), out) != 0:
        raise ValueError("fp_rolling_mean failed")
    return list(out)


def rolling_sum(values: Sequence[float], window: int) -> List[float]:
    lib = _lib_loaded()
    arr, n = _as_array(values)
    out = (ctypes.c_double * n)()
    if lib.fp_rolling_sum(arr, n, int(window), out) != 0:
        raise ValueError("fp_rolling_sum failed")
    return list(out)


def histogram(values: Sequence[float], min_v: float, max_v: float, bins: int) -> List[int]:
    lib = _lib_loaded()
    arr, n = _as_array(values)
    counts = (ctypes.c_size_t * bins)()
    if lib.fp_histogram_fill(arr, n, float(min_v), float(max_v), int(bins), counts) != 0:
        raise ValueError("fp_histogram_fill failed")
    return [int(c) for c in counts]
