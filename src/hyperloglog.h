#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <cmath>
#include "hash_func_gen.h"

class HyperLogLog {
public:
    HyperLogLog(int b, HashFuncGen::Hasher64 hasher);

    void add(const std::string& x);
    double estimate() const;

    int b() const { return b_; }
    std::size_t m() const { return m_; }
    const std::vector<std::uint8_t>& registers() const { return regs_; }

private:
    int b_;
    std::size_t m_;
    HashFuncGen::Hasher64 hasher_;
    std::vector<std::uint8_t> regs_;

    static double alpha_(std::size_t m);
    static int rho_(std::uint64_t w, int max_bits);
};
