#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <variant>
#include <exception>
#include "MarketDataFeed.h"
#include "OrderBook.h"
#include "Strategy.h"
#include "MeanReversionStrategy.h"
#include "TrendFollowingStrategy.h"
#include "Portfolio.h"
#include "Reporting.h"

using namespace std;

int main(int argc, char** argv)
{
    try {
    string csvfile = "data/market_data.csv";
    if (argc > 1) csvfile = argv[1];

    string stratChoice = "meanrev";
    if (argc > 2) stratChoice = argv[2];

    cout << "=== Trading Platform ===" << endl;
    cout << "file: " << csvfile << endl;

    MarketDataFeed feed(csvfile);
    OrderBook book;
    Portfolio portfolio(1000000, 50);

    // choisir la strat
    unique_ptr<Strategy> strat;
    if (stratChoice == "trend")
        strat = make_unique<TrendFollowingStrategy>(5, 20);
    else
        strat = make_unique<MeanReversionStrategy>(20, 2.0);

    cout << "strat: " << strat->getName() << endl << endl;

    int eventCount = 0;
    vector<double> equityCurve;

    while (feed.has_next()) {
        auto ev = feed.next_event();
        if (!ev) break;

        // visit pour traiter le variant
        // (j ai trouvé ca sur stackoverflow c est un peu bizarre mais ca marche)
        visit([&](auto &&arg) {
            using T = decay_t<decltype(arg)>;
            if constexpr (is_same_v<T, OrderAdd>) {
                book.setTimestamp(arg.timestamp);
                book.addOrder(arg);
            } else if constexpr (is_same_v<T, OrderRemove>) {
                book.removeOrder(arg.order_id);
            }
        }, *ev);

        eventCount++;

        MarketData md = book.getSnapshot();
        if (md.best_bid <= 0 || md.best_ask <= 0) continue;

        Signal sig = strat->onData(md);
        if (sig == Signal::HOLD) continue;

        // construire l ordre
        Order ord;
        ord.type = OrderType::MARKET;
        ord.qty = 1;
        if (sig == Signal::BUY) {
            ord.side = Side::BID;
            ord.price = md.best_ask;
        } else {
            ord.side = Side::ASK;
            ord.price = md.best_bid;
        }

        if (!portfolio.checkRisk(ord)) continue;

        auto trade = book.tryMatch(ord);
        if (trade.has_value()) {
            portfolio.onTrade(trade.value());
        }

        // equity curve pour le sharpe
        double mid = (md.best_bid + md.best_ask) / 2;
        equityCurve.push_back(portfolio.getCash() + portfolio.getPosition() * mid);
    }

    cout << eventCount << " events" << endl;
    book.print(3);

    double lastPx = book.bestBid();
    if (lastPx <= 0) lastPx = 100;

    Reporting report;
    report.printReport(portfolio, lastPx, equityCurve);
    report.exportEquityCurve(equityCurve, "equity_curve.csv");

    return 0;
    }
    catch (const exception &e) {
        cerr << "[ERREUR] " << e.what() << endl;
        return 1;
    }
}
