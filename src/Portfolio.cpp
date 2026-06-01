#include "Portfolio.h"
#include <cmath>

using namespace std;

Portfolio::Portfolio(double cash, int maxPos)
{
    this->cash = cash;
    this->initialCash = cash;
    this->position = 0;
    this->realizedPnl = 0;
    this->avgPrice = 0;
    this->maxPosition = maxPos;
}

bool Portfolio::checkRisk(const Order &o) {
    int newPos = position;
    if (o.side == Side::BID) newPos += o.qty;
    else newPos -= o.qty;

    if (abs(newPos) > maxPosition) {
        cerr << "[RISK] position " << newPos << " > max " << maxPosition << " -> rejet" << endl;
        return false;
    }
    return true;
}

void Portfolio::onTrade(const Trade &t) {
    trades.push_back(t);

    // mise a jour position et pnl
    // c est un peu compliqué avec les longs/shorts
    if (t.side == Side::BID) {
        // on achete
        if (position >= 0) {
            // on rajoute a la pos longue
            double totalCost = avgPrice * position + t.price * t.qty;
            position += t.qty;
            if (position != 0)
                avgPrice = totalCost / position;
        } else {
            // on rachete du short
            realizedPnl += (avgPrice - t.price) * t.qty;
            position += t.qty;
            if (position > 0)
                avgPrice = t.price; // on flip
        }
        cash -= t.price * t.qty;
    }
    else {
        // on vend
        if (position > 0) {
            // on decharge du long
            realizedPnl += (t.price - avgPrice) * t.qty;
            position -= t.qty;
            if (position < 0)
                avgPrice = t.price; // flip short
        } else {
            // on ajoute au short
            double totalCost = avgPrice * abs(position) + t.price * t.qty;
            position -= t.qty;
            if (position != 0)
                avgPrice = totalCost / abs(position);
        }
        cash += t.price * t.qty;
    }
}

double Portfolio::getTotalPnl(double currentPrice) {
    return cash + position * currentPrice - initialCash;
}
