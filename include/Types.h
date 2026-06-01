#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <cstdint>
#include <iostream>
#include <variant>

enum class Side { BID, ASK };

struct OrderAdd {
    int64_t timestamp;
    int order_id;
    Side side;
    double price;
    int qty;
};

struct OrderRemove {
    int64_t timestamp;
    int order_id;
};

// refactorisé avec variant comme demandé dans le sujet
using FeedEvent = std::variant<OrderAdd, OrderRemove>;

struct MarketData {
    int64_t timestamp;
    double best_bid;
    double best_ask;
    double last_price;
    int64_t volume;
};

enum class Signal { BUY, SELL, HOLD };

// ordres de la strat
enum class OrderType { MARKET, LIMIT };
struct Order {
    OrderType type;
    Side side;
    double price;
    int qty;
};

struct Trade {
    int64_t timestamp;
    double price;
    int qty;
    Side side;
};

#endif
