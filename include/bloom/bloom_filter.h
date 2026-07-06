#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace bloom {

/// A probabilistic set with a tunable false-positive rate.
///
/// k independent probes are derived from a single FNV-1a hash via double
/// hashing (h_i = h1 + i * h2), so inserting a key only scans its bytes once.
class BloomFilter {
public:
    /// Sizes the filter for `expectedItems` with at most
    /// `falsePositiveRate` false positives.
    BloomFilter(std::size_t expectedItems, double falsePositiveRate);

    /// Inserts a key.
    void Add(std::string_view key);

    /// Returns false only if the key was definitely not inserted.
    bool MightContain(std::string_view key) const;

    /// Number of bits in the underlying array.
    std::size_t BitCount() const;

    /// Number of hash probes per key.
    std::size_t HashCount() const;

    /// Number of keys inserted so far.
    std::size_t ItemCount() const;

    /// Estimated false-positive rate at the current fill level.
    double EstimatedFalsePositiveRate() const;

private:
    bool TestBit(std::size_t index) const;
    void SetBit(std::size_t index);
    std::size_t Index(std::string_view key, std::size_t i) const;

    std::vector<std::uint64_t> bits_;
    std::size_t bitCount_ = 0;
    std::size_t hashCount_ = 0;
    std::size_t itemCount_ = 0;
};

}  // namespace bloom
