#include <gtest/gtest.h>
#include "Types.h"
#include "OrderBook.h"
#include "Portfolio.h"
#include "TimeSeries.h"
#include "MeanReversionStrategy.h"
#include "TrendFollowingStrategy.h"

// --- orderbook ---

TEST(OrderBook, AddBid) {
    OrderBook ob;
    OrderAdd o;
    o.timestamp = 1; o.order_id = 42; o.side = Side::BID;
    o.price = 99.73; o.qty = 7;
    ob.addOrder(o);
    EXPECT_NEAR(ob.bestBid(), 99.73, 0.001);
}

TEST(OrderBook, AddMultipleAsks) {
    OrderBook ob;
    OrderAdd o1; o1.timestamp=1; o1.order_id=1; o1.side=Side::ASK; o1.price=101.2; o1.qty=3;
    OrderAdd o2; o2.timestamp=1; o2.order_id=2; o2.side=Side::ASK; o2.price=100.8; o2.qty=5;
    ob.addOrder(o1);
    ob.addOrder(o2);
    EXPECT_NEAR(ob.bestAsk(), 100.8, 0.001);
}

TEST(OrderBook, RemoveOrder) {
    OrderBook ob;
    OrderAdd o; o.timestamp=1; o.order_id=10; o.side=Side::BID; o.price=50.0; o.qty=3;
    ob.addOrder(o);
    ob.removeOrder(10);
    EXPECT_DOUBLE_EQ(ob.bestBid(), 0);
}

TEST(OrderBook, MatchBuy) {
    OrderBook ob;
    OrderAdd ask; ask.timestamp=1; ask.order_id=1; ask.side=Side::ASK; ask.price=100.25; ask.qty=10;
    ob.addOrder(ask);

    Order buy;
    buy.type = OrderType::MARKET; buy.side = Side::BID; buy.price=100.25; buy.qty=4;
    auto t = ob.tryMatch(buy);
    ASSERT_TRUE(t.has_value());
    EXPECT_NEAR(t->price, 100.25, 0.001);
    EXPECT_EQ(t->qty, 4);
}

TEST(OrderBook, MatchRejectNotEnough) {
    OrderBook ob;
    OrderAdd ask; ask.timestamp=1; ask.order_id=1; ask.side=Side::ASK; ask.price=100.0; ask.qty=3;
    ob.addOrder(ask);

    Order buy;
    buy.type = OrderType::MARKET; buy.side = Side::BID; buy.price=100; buy.qty=10;
    auto t = ob.tryMatch(buy);
    ASSERT_FALSE(t.has_value()); // tout ou rien
}

// --- portfolio ---

TEST(Portfolio, RiskLimit) {
    Portfolio pf(50000, 5);

    Order o; o.type=OrderType::MARKET; o.side=Side::BID; o.price=100; o.qty=3;
    EXPECT_TRUE(pf.checkRisk(o));

    o.qty = 8;
    EXPECT_FALSE(pf.checkRisk(o));
}

TEST(Portfolio, RoundTrip) {
    Portfolio pf(10000, 100);

    Trade buy; buy.timestamp=1; buy.price=50.0; buy.qty=2; buy.side=Side::BID;
    pf.onTrade(buy);
    EXPECT_EQ(pf.getPosition(), 2);
    EXPECT_NEAR(pf.getCash(), 10000 - 100, 0.01);

    Trade sell; sell.timestamp=2; sell.price=55.0; sell.qty=2; sell.side=Side::ASK;
    pf.onTrade(sell);
    EXPECT_EQ(pf.getPosition(), 0);
    EXPECT_NEAR(pf.getRealizedPnl(), 10.0, 0.01); // (55-50)*2
}

// --- timeseries ---

TEST(TimeSeries, MeanAndStd) {
    TimeSeries<double> ts(4);
    ts.add(10.5);
    ts.add(11.2);
    ts.add(9.8);
    ts.add(10.1);
    // mean = 10.4
    EXPECT_NEAR(ts.mean(), 10.4, 0.01);
    EXPECT_TRUE(ts.isFull());
    // ajout d un 5e -> le 10.5 devrait sortir
    ts.add(12.0);
    EXPECT_NEAR(ts.mean(), (11.2+9.8+10.1+12.0)/4, 0.01);
}

// --- strat ---

TEST(Strategy, MeanRevNeedsPeriod) {
    MeanReversionStrategy s(10, 2.0);
    MarketData md;
    md.timestamp=1; md.best_bid=100; md.best_ask=100.5; md.last_price=100.25; md.volume=0;
    // pas assez de data
    for (int i = 0; i < 8; i++)
        EXPECT_EQ(s.onData(md), Signal::HOLD);
}
