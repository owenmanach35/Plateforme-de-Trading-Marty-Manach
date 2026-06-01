#include "TrendFollowingStrategy.h"

TrendFollowingStrategy::TrendFollowingStrategy(int shortW, int longW)
    : shortWindow(shortW), longWindow(longW), prevShortAbove(false), firstTime(true)
{
}

Signal TrendFollowingStrategy::onData(const MarketData &md)
{
    double mid = (md.best_bid + md.best_ask) / 2.0;

    shortPrices.push_back(mid);
    longPrices.push_back(mid);
    if ((int)shortPrices.size() > shortWindow) shortPrices.pop_front();
    if ((int)longPrices.size() > longWindow) longPrices.pop_front();

    if ((int)longPrices.size() < longWindow) return Signal::HOLD;

    // calc moyennes
    double shortAvg = 0, longAvg = 0;
    for (auto p : shortPrices) shortAvg += p;
    shortAvg /= shortPrices.size();
    for (auto p : longPrices) longAvg += p;
    longAvg /= longPrices.size();

    bool shortAbove = shortAvg > longAvg;

    if (firstTime) {
        firstTime = false;
        prevShortAbove = shortAbove;
        return Signal::HOLD;
    }

    Signal sig = Signal::HOLD;

    // croisement
    if (shortAbove && !prevShortAbove) sig = Signal::BUY;
    else if (!shortAbove && prevShortAbove) sig = Signal::SELL;

    prevShortAbove = shortAbove;
    return sig;
}
