#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Types.h"
#include <vector>
#include <optional>
#include <algorithm>

struct BookEntry {
    int order_id;
    Side side;
    double price;
    int qty;
    int64_t ts;
};

class OrderBook {
public:
    void addOrder(const OrderAdd &o);
    void removeOrder(int order_id);

    // matching
    std::optional<Trade> tryMatch(const Order &order);

    double bestBid();
    double bestAsk();
    double getSpread();

    MarketData getSnapshot();
    void print(int levels);

    void setTimestamp(int64_t t) { _ts = t; }

private:
    std::vector<BookEntry> bids;
    std::vector<BookEntry> asks;

    double lastPrice = 0;
    int64_t totalVol = 0;
    int64_t _ts = 0;

    void sortBook();
};

#endif
