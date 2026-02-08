#pragma once
#include <string>
#include <vector>
#include <random>
#include <cstdint>

class RandomStreamGen {
public:
    explicit RandomStreamGen(std::uint64_t seed = 1);

    std::vector<std::string> generate(std::size_t n,
                                      double p_new,
                                      std::size_t max_len = 30);

    std::vector<std::size_t> splitPrefixLengths(std::size_t n, double step) const;

private:
    std::mt19937_64 rng_;
    char randomChar_();
    std::string randomString_(std::size_t max_len);
};
