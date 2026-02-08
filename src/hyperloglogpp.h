#pragma once
#include "hyperloglog.h"

class HyperLogLogPlusPlusLite {
public:
    HyperLogLogPlusPlusLite(int b, HashFuncGen::Hasher64 hasher);

    void add(const std::string& x);
    double estimate() const;

private:
    HyperLogLog core_;
};
