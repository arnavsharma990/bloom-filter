#include "bloom/bloom_filter.h"

#include <cassert>
#include <cstddef>
#include <string>

int main() {
    {
        bloom::BloomFilter filter(1000, 0.01);
        assert(filter.BitCount() >= 9000);
        assert(filter.BitCount() <= 10000);
        assert(filter.HashCount() == 7);
    }

    {
        bloom::BloomFilter filter(100, 0.05);
        assert(!filter.MightContain("anything"));
        assert(!filter.MightContain(""));
    }

