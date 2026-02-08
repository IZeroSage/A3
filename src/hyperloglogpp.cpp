#include "hyperloglogpp.h"

HyperLogLogPlusPlusLite::HyperLogLogPlusPlusLite(int b, HashFuncGen::Hasher64 hasher)
    : core_(b, hasher) {}

void HyperLogLogPlusPlusLite::add(const std::string& x) {
    core_.add(x);
}

double HyperLogLogPlusPlusLite::estimate() const {
    return core_.estimate();
}
