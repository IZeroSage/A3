#include "random_stream_gen.h"
#include <algorithm>
#include <stdexcept>

RandomStreamGen::RandomStreamGen(std::uint64_t seed) : rng_(seed) {}

char RandomStreamGen::randomChar_() {
    static const std::string alphabet =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789-";
    std::uniform_int_distribution<std::size_t> dist(0, alphabet.size() - 1);
    return alphabet[dist(rng_)];
}

std::string RandomStreamGen::randomString_(std::size_t max_len) {
    if (max_len == 0) return "";
    std::uniform_int_distribution<std::size_t> len_dist(1, max_len);
    std::size_t len = len_dist(rng_);
    std::string s;
    s.reserve(len);
    for (std::size_t i = 0; i < len; ++i) s.push_back(randomChar_());
    return s;
}

std::vector<std::string> RandomStreamGen::generate(std::size_t n, double p_new, std::size_t max_len) {
    if (!(p_new >= 0.0 && p_new <= 1.0)) throw std::invalid_argument("p_new must be in [0,1]");
    std::vector<std::string> out;
    out.reserve(n);
    std::vector<std::string> uniques;
    uniques.reserve(n);

    std::uniform_real_distribution<double> u01(0.0, 1.0);
    for (std::size_t i = 0; i < n; ++i) {
        bool make_new = uniques.empty() || (u01(rng_) < p_new);
        if (make_new) {
            std::string s = randomString_(max_len);
            uniques.push_back(s);
            out.push_back(std::move(s));
        } else {
            std::uniform_int_distribution<std::size_t> pick(0, uniques.size() - 1);
            out.push_back(uniques[pick(rng_)]);
        }
    }
    return out;
}

std::vector<std::size_t> RandomStreamGen::splitPrefixLengths(std::size_t n, double step) const {
    if (n == 0) return {0};
    if (!(step > 0.0 && step <= 1.0)) throw std::invalid_argument("step must be in (0,1]");
    std::vector<std::size_t> lens;
    for (double frac = step; frac <= 1.0 + 1e-12; frac += step) {
        std::size_t len = static_cast<std::size_t>(frac * static_cast<double>(n) + 0.5);
        len = std::min<std::size_t>(std::max<std::size_t>(len, 1), n);
        if (lens.empty() || lens.back() != len) lens.push_back(len);
    }
    if (lens.back() != n) lens.push_back(n);
    return lens;
}
