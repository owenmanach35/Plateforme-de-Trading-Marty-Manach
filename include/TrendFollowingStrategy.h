#ifndef TRENDFOLLOWING_H
#define TRENDFOLLOWING_H

#include "Strategy.h"
#include <deque>

class TrendFollowingStrategy : public Strategy {
public:
    TrendFollowingStrategy(int shortW, int longW);

    Signal onData(const MarketData &md) override;
    std::string getName() override { return "TrendFollowing_MA"; }

private:
    int shortWindow;
    int longWindow;
    std::deque<double> shortPrices;
    std::deque<double> longPrices;
    bool prevShortAbove;
    bool firstTime;
};

#endif
