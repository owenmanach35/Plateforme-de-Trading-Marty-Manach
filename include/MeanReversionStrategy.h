#pragma once
#include "Strategy.h"
#include "TimeSeries.h"

class MeanReversionStrategy : public Strategy {
public:
    MeanReversionStrategy(int period, double nstd) : prices(period), _nstd(nstd) {}

    Signal onData(const MarketData &md) override;
    std::string getName() override { return "MeanReversion_Bollinger"; }

private:
    TimeSeries<double> prices;
    double _nstd;
    //int _period;  // plus besoin, c est dans TimeSeries
};
