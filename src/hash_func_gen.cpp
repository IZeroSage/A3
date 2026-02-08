#include "hash_func_gen.h"

static inline std::uint64_t splitmix64(std::uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static inline std::uint64_t fnv1a64(const std::string& s, std::uint64_t seed) {
    std::uint64_t h = 1469598103934665603ULL ^ seed;
    for (unsigned char c : s) {
        h ^= static_cast<std::uint64_t>(c);
        h *= 1099511628211ULL;
    }
    return h;
}

std::uint32_t HashFuncGen::Hasher32::operator()(const std::string& s) const {
    std::uint64_t h64 = fnv1a64(s, seed);
    h64 = splitmix64(h64);
    return static_cast<std::uint32_t>(h64 & 0xffffffffULL);
}

std::uint64_t HashFuncGen::Hasher64::operator()(const std::string& s) const {
    std::uint64_t h64 = fnv1a64(s, seed);
    return splitmix64(h64);
}

HashFuncGen::HashFuncGen(std::uint64_t seed) : state_(seed ? seed : 1ULL) {}

std::uint64_t HashFuncGen::nextSeed_() {
    state_ = splitmix64(state_);
    return state_;
}

HashFuncGen::Hasher32 HashFuncGen::make32() { return Hasher32{nextSeed_()}; }
HashFuncGen::Hasher64 HashFuncGen::make64() { return Hasher64{nextSeed_()}; }

std::vector<HashFuncGen::Hasher32> HashFuncGen::make32Many(std::size_t k) {
    std::vector<Hasher32> v;
    v.reserve(k);
    for (std::size_t i = 0; i < k; ++i) v.push_back(make32());
    return v;
}

std::vector<HashFuncGen::Hasher64> HashFuncGen::make64Many(std::size_t k) {
    std::vector<Hasher64> v;
    v.reserve(k);
    for (std::size_t i = 0; i < k; ++i) v.push_back(make64());
    return v;
}
