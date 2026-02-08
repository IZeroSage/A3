#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <iomanip>
#include <stdexcept>

#include "random_stream_gen.h"
#include "hash_func_gen.h"
#include "hyperloglog.h"
#include "hyperloglogpp.h"

struct Args {
    int streams = 30;
    std::size_t n = 200000;
    double step = 0.05;
    int b = 12;
    double pnew = 0.55;
    std::uint64_t seed = 42;
    std::string out = "results.csv";
};

static Args parse(int argc, char** argv) {
    Args a;
    for (int i = 1; i < argc; ++i) {
        std::string k = argv[i];
        auto need = [&](const char* name) {
            if (i + 1 >= argc) throw std::runtime_error(std::string("missing value for ") + name);
            return std::string(argv[++i]);
        };
        if (k == "--streams") a.streams = std::stoi(need("--streams"));
        else if (k == "--n") a.n = static_cast<std::size_t>(std::stoull(need("--n")));
        else if (k == "--step") a.step = std::stod(need("--step"));
        else if (k == "--b") a.b = std::stoi(need("--b"));
        else if (k == "--pnew") a.pnew = std::stod(need("--pnew"));
        else if (k == "--seed") a.seed = static_cast<std::uint64_t>(std::stoull(need("--seed")));
        else if (k == "--out") a.out = need("--out");
        else if (k == "--help" || k == "-h") {
            std::cout << "Usage: a3_hll [--streams K] [--n N] [--step s] [--b B] [--pnew p] [--seed S] [--out file.csv]\n";
            std::exit(0);
        } else {
            throw std::runtime_error("unknown argument: " + k);
        }
    }
    if (!(a.step > 0.0 && a.step <= 1.0)) throw std::runtime_error("--step must be in (0,1]");
    if (!(a.pnew >= 0.0 && a.pnew <= 1.0)) throw std::runtime_error("--pnew must be in [0,1]");
    if (a.b < 4 || a.b > 20) throw std::runtime_error("--b must be in [4,20]");
    return a;
}

static std::size_t exactF0(const std::vector<std::string>& stream, std::size_t prefix_len) {
    std::unordered_set<std::string> s;
    s.reserve(prefix_len * 2);
    for (std::size_t i = 0; i < prefix_len; ++i) s.insert(stream[i]);
    return s.size();
}

int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Args args = parse(argc, argv);

    RandomStreamGen gen(args.seed);
    HashFuncGen hgen(args.seed ^ 0xA3A3A3A3ULL);
    auto hasher64 = hgen.make64();

    std::ofstream out(args.out);
    out << "stream_id,t_frac,prefix_len,true_f0,hll_est,hllpp_est\n";
    out << std::fixed << std::setprecision(6);

    for (int sid = 0; sid < args.streams; ++sid) {
        auto stream = gen.generate(args.n, args.pnew, 30);
        auto lens = gen.splitPrefixLengths(args.n, args.step);

        for (std::size_t L : lens) {
            HyperLogLog hll(args.b, hasher64);
            HyperLogLogPlusPlusLite hllpp(args.b, hasher64);

            for (std::size_t i = 0; i < L; ++i) {
                hll.add(stream[i]);
                hllpp.add(stream[i]);
            }

            std::size_t f0 = exactF0(stream, L);
            double est = hll.estimate();
            double estpp = hllpp.estimate();
            double frac = static_cast<double>(L) / static_cast<double>(args.n);

            out << sid << "," << frac << "," << L << "," << f0 << "," << est << "," << estpp << "\n";
        }
    }

    return 0;
}
