# bloom-filter

A compact Bloom filter in C++17 with no dependencies outside the standard
library.

The filter is sized from the expected number of items and a target
false-positive rate:

- bit array: `m = ceil(-n * ln(p) / ln(2)^2)`
- probes per key: `k = round((m / n) * ln(2))`

Probes use double hashing over one FNV-1a pass: `h_i = (h1 + i * h2) % m`,
with `h2` derived from a MurmurHash3 finalizer and forced odd.

## Build

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Layout

- `include/bloom/bloom_filter.h` - public interface
- `src/bloom_filter.cpp` - implementation
- `tests/bloom_test.cpp` - assert-based test suite

## Tuning

- Size for the number of items you will insert, not the number you have now:
  a filter filled past its design point degrades quickly.
- `EstimatedFalsePositiveRate()` reports the rate for the current fill, which
  is useful for deciding when to rebuild the filter.
- False positives are possible, false negatives are not: `MightContain`
  returning true means "maybe", returning false means "definitely not".
