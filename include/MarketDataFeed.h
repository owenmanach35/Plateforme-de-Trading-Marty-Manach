#pragma once
#include "Types.h"
#include <string>
#include <fstream>
#include <vector>
#include <optional>

class MarketDataFeed {
public:
    MarketDataFeed(const std::string &filename);
    ~MarketDataFeed();

    bool has_next();
    std::optional<FeedEvent> next_event();

private:
    std::ifstream file;
    std::string current_line;
    int lineno;
    bool done;

    FeedEvent parseLine(const std::string &line);
};
