#include "OrderBook.h"
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <algorithm>

using namespace std;

void OrderBook::sortBook() {
    // Price-time priority :
    // - bids : meilleur prix d'abord, puis ordre le plus ancien
    // - asks : meilleur prix d'abord, puis ordre le plus ancien
    sort(bids.begin(), bids.end(), [](const BookEntry &a, const BookEntry &b) {
        if (a.price == b.price) return a.ts < b.ts;
        return a.price > b.price;
    });
    sort(asks.begin(), asks.end(), [](const BookEntry &a, const BookEntry &b) {
        if (a.price == b.price) return a.ts < b.ts;
        return a.price < b.price;
    });
}

void OrderBook::addOrder(const OrderAdd &o) {
    BookEntry entry;
    entry.order_id = o.order_id;
    entry.side = o.side;
    entry.price = o.price;
    entry.qty = o.qty;
    entry.ts = o.timestamp;

    if (o.side == Side::BID)
        bids.push_back(entry);
    else
        asks.push_back(entry);
}

void OrderBook::removeOrder(int order_id) {
    // cherche dans les bids d'abord
    for (int i = 0; i < (int)bids.size(); i++) {
        if (bids[i].order_id == order_id) {
            bids.erase(bids.begin() + i);
            return;
        }
    }
    // sinon dans les asks
    for (int i = 0; i < (int)asks.size(); i++) {
        if (asks[i].order_id == order_id) {
            asks.erase(asks.begin() + i);
            return;
        }
    }
    cerr << "[WARN] removeOrder: ordre " << order_id
         << " introuvable dans le carnet" << endl;
}

double OrderBook::bestBid() {
    if (bids.empty()) return 0;
    sortBook();
    return bids[0].price;
}

double OrderBook::bestAsk() {
    if (asks.empty()) return 0;
    sortBook();
    return asks[0].price;
}

double OrderBook::getSpread() {
    double bb = bestBid();
    double ba = bestAsk();
    if (bb == 0 || ba == 0) return 0;
    return ba - bb;
}

MarketData OrderBook::getSnapshot() {
    MarketData md;
    md.timestamp = _ts;
    md.best_bid = bestBid();
    md.best_ask = bestAsk();
    md.last_price = lastPrice;
    md.volume = totalVol;
    return md;
}

std::optional<Trade> OrderBook::tryMatch(const Order &order) {
    sortBook();

    if (order.side == Side::BID) {
        // on achete -> on match contre les asks
        if (asks.empty()) return nullopt;

        double askPrice = asks[0].price;

        // limit: check que notre prix >= ask
        if (order.type == OrderType::LIMIT && order.price < askPrice)
            return nullopt;

        // tout ou rien: faut assez de qty au meilleur prix
        int availableQty = 0;
        for (auto &a : asks) {
            if (a.price == askPrice) availableQty += a.qty;
        }
        if (availableQty < order.qty) return nullopt;

        // ok on execute
        int remaining = order.qty;
        int idx = 0;
        while (remaining > 0 && idx < (int)asks.size()) {
            if (asks[idx].price != askPrice) { idx++; continue; }

            if (asks[idx].qty <= remaining) {
                remaining -= asks[idx].qty;
                asks.erase(asks.begin() + idx);
            } else {
                asks[idx].qty -= remaining;
                remaining = 0;
            }
        }

        lastPrice = askPrice;
        totalVol += order.qty;
        Trade t;
        t.timestamp = _ts;
        t.price = askPrice;
        t.qty = order.qty;
        t.side = Side::BID;
        return t;

    } else {
        // on vend -> match contre les bids
        if (bids.empty()) return nullopt;

        double bidPrice = bids[0].price;

        if (order.type == OrderType::LIMIT && order.price > bidPrice)
            return nullopt;

        int availableQty = 0;
        for (auto &b : bids) {
            if (b.price == bidPrice) availableQty += b.qty;
        }
        if (availableQty < order.qty) return nullopt;

        int remaining = order.qty;
        int idx = 0;
        while (remaining > 0 && idx < (int)bids.size()) {
            if (bids[idx].price != bidPrice) { idx++; continue; }

            if (bids[idx].qty <= remaining) {
                remaining -= bids[idx].qty;
                bids.erase(bids.begin() + idx);
            } else {
                bids[idx].qty -= remaining;
                remaining = 0;
            }
        }

        lastPrice = bidPrice;
        totalVol += order.qty;
        Trade t;
        t.timestamp = _ts;
        t.price = bidPrice;
        t.qty = order.qty;
        t.side = Side::ASK;
        return t;
    }
}

void OrderBook::print(int levels) {
    sortBook();
    cout << endl;
    cout << "  --- ORDER BOOK ---" << endl;

    // affiche asks en haut (inversé)
    int nbask = min(levels, (int)asks.size());
    for (int i = nbask - 1; i >= 0; i--) {
        printf("  %20s %8.2f  %-6d\n", "", asks[i].price, asks[i].qty);
    }
    cout << "  --------------------" << endl;
    int nbbid = min(levels, (int)bids.size());
    for (int i = 0; i < nbbid; i++) {
        printf("  %-6d %8.2f\n", bids[i].qty, bids[i].price);
    }
    cout << endl;
}
