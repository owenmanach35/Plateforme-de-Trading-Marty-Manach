#pragma once
#include "Types.h"
#include <vector>
#include <iostream>

class Portfolio {
public:
    Portfolio(double cash, int maxPos);

    bool checkRisk(const Order &o);
    void onTrade(const Trade &t);

    double getCash() { return cash; }
    int getPosition() { return position; }
    double getRealizedPnl() { return realizedPnl; }
    double getTotalPnl(double currentPrice);

    std::vector<Trade>& getTrades() { return trades; }
    int getMaxPos() { return maxPosition; }

private:
    double cash;
    double initialCash;
    int position;
    double realizedPnl;
    double avgPrice; // prix moyen d entree
    int maxPosition;
    std::vector<Trade> trades;
};
