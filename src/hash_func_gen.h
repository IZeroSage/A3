#pragma once
#include <cstdint>
#include <string>
#include <vector>

class HashFuncGen {
public:
    explicit HashFuncGen(std::uint64_t seed = 1);

    struct Hasher32 {
        std::uint64_t seed;
        std::uint32_t operator()(const std::string& s) const;
    };

    struct Hasher64 {
        std::uint64_t seed;
        std::uint64_t operator()(const std::string& s) const;
    };

    Hasher32 make32();
    Hasher64 make64();
    std::vector<Hasher32> make32Many(std::size_t k);
    std::vector<Hasher64> make64Many(std::size_t k);

private:
    std::uint64_t nextSeed_();
    std::uint64_t state_;
};
