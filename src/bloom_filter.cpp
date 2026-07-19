#include "bloom/bloom_filter.h"

#include <algorithm>
#include <cmath>

namespace bloom {
namespace {

constexpr std::uint64_t kFnvOffset = 14695981039346656037ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;

std::uint64_t Fnv1a(std::string_view data) {
    std::uint64_t hash = kFnvOffset;
    for (unsigned char byte : data) {
        hash ^= byte;
        hash *= kFnvPrime;
    }
    return hash;
}

// MurmurHash3 finalizer: avalanches the FNV output into a second,
// independent-looking hash for double hashing.
std::uint64_t Mix(std::uint64_t x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

}  // namespace

BloomFilter::BloomFilter(std::size_t expectedItems, double falsePositiveRate) {
    const double fp = std::clamp(falsePositiveRate, 1e-9, 0.5);
    const double ln2 = std::log(2.0);
    const double bitsPerItem = -std::log(fp) / (ln2 * ln2);

    bitCount_ = std::max<std::size_t>(
        64, static_cast<std::size_t>(std::ceil(bitsPerItem * std::max<std::size_t>(1, expectedItems))));
    hashCount_ = std::max<std::size_t>(
        1, static_cast<std::size_t>(std::round(bitsPerItem * ln2)));
    bits_.assign((bitCount_ + 63) / 64, 0);
}

std::size_t BloomFilter::BitCount() const { return bitCount_; }

std::size_t BloomFilter::HashCount() const { return hashCount_; }

bool BloomFilter::TestBit(std::size_t index) const {
    return (bits_[index / 64] >> (index % 64)) & 1ULL;
}

void BloomFilter::SetBit(std::size_t index) {
    bits_[index / 64] |= 1ULL << (index % 64);
}

std::size_t BloomFilter::Index(std::string_view key, std::size_t i) const {
    const std::uint64_t h1 = Fnv1a(key);
    const std::uint64_t h2 = Mix(h1) | 1ULL;  // odd stride covers the whole array
    return static_cast<std::size_t>((h1 + i * h2) % bitCount_);
}

bool BloomFilter::MightContain(std::string_view key) const {
    for (std::size_t i = 0; i < hashCount_; ++i) {
        if (!TestBit(Index(key, i))) {
            return false;
        }
    }
    return true;
}

void BloomFilter::Add(std::string_view key) {
    for (std::size_t i = 0; i < hashCount_; ++i) {
        SetBit(Index(key, i));
    }
    ++itemCount_;
}

std::size_t BloomFilter::ItemCount() const { return itemCount_; }

double BloomFilter::EstimatedFalsePositiveRate() const {
    const double fill =
        static_cast<double>(itemCount_ * hashCount_) / static_cast<double>(bitCount_);
    return std::pow(1.0 - std::exp(-fill), static_cast<double>(hashCount_));
}

}  // namespace bloom
