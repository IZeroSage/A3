#include "hyperloglog.h"

HyperLogLog::HyperLogLog(int b, HashFuncGen::Hasher64 hasher)
    : b_(b), m_(static_cast<std::size_t>(1ULL << b)), hasher_(hasher), regs_(m_, 0) {}

int HyperLogLog::rho_(std::uint64_t w, int max_bits) {
    if (w == 0) return max_bits + 1;
#if defined(__GNUG__) || defined(__clang__)
    int lz = __builtin_clzll(w);
    int r = lz + 1;
#else
    int leading = 0;
    while ((w & (1ULL << 63)) == 0) { w <<= 1; ++leading; }
    int r = leading + 1;
#endif
    int cap = max_bits + 1;
    return r > cap ? cap : r;
}

double HyperLogLog::alpha_(std::size_t m) {
    if (m == 16) return 0.673;
    if (m == 32) return 0.697;
    if (m == 64) return 0.709;
    return 0.7213 / (1.0 + 1.079 / static_cast<double>(m));
}

void HyperLogLog::add(const std::string& x) {
    std::uint64_t h = hasher_(x);
    std::uint64_t idx = h >> (64 - b_);
    std::uint64_t w = (h << b_);
    int max_bits = 64 - b_;
    int r = rho_(w, max_bits);
    std::uint8_t& reg = regs_[static_cast<std::size_t>(idx)];
    if (r > reg) reg = static_cast<std::uint8_t>(r);
}

double HyperLogLog::estimate() const {
    double sum = 0.0;
    std::size_t zeros = 0;
    for (std::uint8_t v : regs_) {
        sum += std::ldexp(1.0, -static_cast<int>(v));
        if (v == 0) ++zeros;
    }
    double m = static_cast<double>(m_);
    double E = alpha_(m_) * m * m / sum;

    if (zeros != 0) {
        double H = m * std::log(m / static_cast<double>(zeros));
        if (E <= 2.5 * m) E = H;
    }
    return E;
}
