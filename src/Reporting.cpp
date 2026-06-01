#include "Reporting.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <fstream>

using namespace std;

void Reporting::printReport(Portfolio &pf, double lastPrice, vector<double> &equityCurve)
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "       RAPPORT DE SIMULATION" << endl;
    cout << "========================================" << endl;
    cout << fixed << setprecision(2);

    cout << "  P&L total:      " << pf.getTotalPnl(lastPrice) << endl;
    cout << "  P&L realise:    " << pf.getRealizedPnl() << endl;
    cout << "  Nb trades:      " << pf.getTrades().size() << endl;
    cout << "  Position:       " << pf.getPosition() << endl;
    cout << "  Cash:           " << pf.getCash() << endl;

    // win rate
    auto &trades = pf.getTrades();
    int wins = 0;
    // on regarde les trades par paires (achat puis vente)
    // c est pas parfait mais ca donne une idée
    for (int i = 1; i < (int)trades.size(); i++) {
        if (trades[i].side != trades[i-1].side) {
            // c est un round trip
            double pnl;
            if (trades[i].side == Side::ASK) // on a vendu
                pnl = trades[i].price - trades[i-1].price;
            else
                pnl = trades[i-1].price - trades[i].price;
            if (pnl > 0) wins++;
        }
    }
    int roundTrips = 0;
    for (int i = 1; i < (int)trades.size(); i++)
        if (trades[i].side != trades[i-1].side) roundTrips++;

    double winRate = roundTrips > 0 ? (double)wins / roundTrips * 100 : 0;
    cout << "  Win rate:       " << winRate << "%" << endl;

    // max drawdown
    double maxDD = 0;
    double peak = 0;
    for (int i = 0; i < (int)equityCurve.size(); i++) {
        if (equityCurve[i] > peak) peak = equityCurve[i];
        double dd = peak - equityCurve[i];
        if (dd > maxDD) maxDD = dd;
    }
    cout << "  Max Drawdown:   " << maxDD << endl;

    // sharpe ratio
    double sharpe = 0;
    if (equityCurve.size() > 10) {
        vector<double> rets;
        for (int i = 1; i < (int)equityCurve.size(); i++) {
            if (equityCurve[i-1] != 0)
                rets.push_back((equityCurve[i] - equityCurve[i-1]) / equityCurve[i-1]);
        }

        if (rets.size() > 1) {
            double sum = 0;
            for (auto r : rets) sum += r;
            double mean = sum / rets.size();

            double sumSq = 0;
            for (auto r : rets) sumSq += (r - mean) * (r - mean);
            double stdev = sqrt(sumSq / (rets.size() - 1));

            if (stdev > 0.0000001)
                sharpe = (mean / stdev) * sqrt(252);
        }
    }

    cout << setprecision(4);
    cout << "  Sharpe (ann.):  " << sharpe << endl;
    cout << "========================================" << endl;
    cout << endl;
}

void Reporting::exportEquityCurve(vector<double> &curve, const string &filename) {
    ofstream f(filename);
    if (!f.is_open()) {
        cerr << "impossible d ecrire " << filename << endl;
        return;
    }
    f << "step,equity" << endl;
    for (int i = 0; i < (int)curve.size(); i++) {
        f << i << "," << fixed << setprecision(2) << curve[i] << endl;
    }
    f.close();
    cout << "equity curve exportée dans " << filename << endl;
}
