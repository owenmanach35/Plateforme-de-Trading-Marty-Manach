#pragma once
#include "Portfolio.h"
#include <vector>
#include <string>

class Reporting {
public:
    void printReport(Portfolio &pf, double lastPrice, std::vector<double> &equityCurve);
    void exportEquityCurve(std::vector<double> &curve, const std::string &filename);
};
