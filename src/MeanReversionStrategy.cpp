#include "MeanReversionStrategy.h"

Signal MeanReversionStrategy::onData(const MarketData &md) {
    double mid = (md.best_bid + md.best_ask) / 2;
    prices.add(mid);

    if (!prices.isFull())
        return Signal::HOLD;

    double avg = prices.mean();
    double sd = prices.stddev();

    if (sd < 0.0001) return Signal::HOLD;

    double upper = avg + _nstd * sd;
    double lower = avg - _nstd * sd;

    if (mid < lower) return Signal::BUY;
    if (mid > upper) return Signal::SELL;
    return Signal::HOLD;
}
