#pragma once
#include "Types.h"
#include <string>

class Strategy {
public:
    virtual ~Strategy() {}
    virtual Signal onData(const MarketData &md) = 0;
    virtual std::string getName() = 0;
};
