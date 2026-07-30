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

    {
        bloom::BloomFilter filter(100, 0.05);
        for (int i = 0; i < 100; ++i) {
            filter.Add("key-" + std::to_string(i));
        }
        for (int i = 0; i < 100; ++i) {
            assert(filter.MightContain("key-" + std::to_string(i)));
        }
    }

    {
        bloom::BloomFilter filter(10, 0.1);
        assert(filter.ItemCount() == 0);
        filter.Add("a");
        filter.Add("b");
        assert(filter.ItemCount() == 2);
    }

    {
        bloom::BloomFilter filter(100, 0.05);
        const double empty = filter.EstimatedFalsePositiveRate();
        assert(empty == 0.0);

        for (int i = 0; i < 100; ++i) {
            filter.Add(std::to_string(i));
        }
        assert(filter.EstimatedFalsePositiveRate() > empty);
        assert(filter.EstimatedFalsePositiveRate() < 1.0);
    }

    {
        bloom::BloomFilter filter(0, 0.01);
        assert(filter.BitCount() >= 64);
        filter.Add("x");
        assert(filter.MightContain("x"));
    }

    {
        bloom::BloomFilter low(100, 0.0);
        assert(low.HashCount() >= 1);
        assert(low.BitCount() >= 64);

        bloom::BloomFilter high(100, 1.5);
        assert(high.HashCount() >= 1);
        assert(high.BitCount() >= 64);
    }

    {
        bloom::BloomFilter filter(10, 0.1);
        filter.Add("dup");
        filter.Add("dup");
        assert(filter.MightContain("dup"));
        assert(filter.ItemCount() == 2);
    }

    {
        bloom::BloomFilter filter(1000, 0.01);
        const std::string longKey(4096, 'x');
        filter.Add(longKey);
        assert(filter.MightContain(longKey));
        assert(!filter.MightContain(std::string(4096, 'y')));
    }

    {
        bloom::BloomFilter filter(10000, 0.01);
        for (int i = 0; i < 10000; ++i) {
            filter.Add("stress-" + std::to_string(i));
        }
        for (int i = 0; i < 10000; ++i) {
            assert(filter.MightContain("stress-" + std::to_string(i)));
        }
    }

    {
        bloom::BloomFilter filter(1000, 0.01);
        for (int i = 0; i < 1000; ++i) {
            filter.Add("item-" + std::to_string(i));
        }

        std::size_t falsePositives = 0;
        for (int i = 0; i < 10000; ++i) {
            if (filter.MightContain("absent-" + std::to_string(i))) {
                ++falsePositives;
            }
        }
        assert(falsePositives < 500);  // comfortably below 5x the target
    }

    {
        bloom::BloomFilter filter(1, 0.01);
        filter.Add("only");
        assert(filter.MightContain("only"));
    }
}
