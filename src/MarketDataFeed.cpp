#include "MarketDataFeed.h"
#include <sstream>
#include <iostream>
#include <stdexcept>

using namespace std;

MarketDataFeed::MarketDataFeed(const string &filename) : lineno(0), done(false)
{
    file.open(filename);
    if (!file.is_open()) {
        throw runtime_error("MarketDataFeed: impossible d'ouvrir le fichier '" + filename + "'");
    }
    // skip le header
    string header;
    getline(file, header);
    lineno = 1;
}

MarketDataFeed::~MarketDataFeed() {
    if (file.is_open()) file.close();
}

bool MarketDataFeed::has_next() {
    return !done && file.good();
}

FeedEvent MarketDataFeed::parseLine(const string &line) {
    try {
        stringstream ss(line);
        string tok;

        // timestamp
        if (!getline(ss, tok, ',') || tok.empty())
            throw runtime_error("timestamp manquant");
        int64_t ts = stoll(tok);

        // event type
        if (!getline(ss, tok, ',') || tok.empty())
            throw runtime_error("event_type manquant");
        string evtype = tok;

        // order id
        if (!getline(ss, tok, ',') || tok.empty())
            throw runtime_error("order_id manquant");
        int oid = stoi(tok);

        if (evtype == "ADD") {
            if (!getline(ss, tok, ',') || tok.empty())
                throw runtime_error("side manquant pour ADD");
            Side s;
            if (tok == "BID") s = Side::BID;
            else if (tok == "ASK") s = Side::ASK;
            else throw runtime_error("side invalide '" + tok + "'");

            if (!getline(ss, tok, ',') || tok.empty())
                throw runtime_error("price manquant pour ADD");
            double px = stod(tok);

            if (!getline(ss, tok, ',') || tok.empty())
                throw runtime_error("quantity manquante pour ADD");
            int q = stoi(tok);

            if (px <= 0) throw runtime_error("price doit etre positif");
            if (q <= 0) throw runtime_error("quantity doit etre positive");

            return OrderAdd{ts, oid, s, px, q};
        }

        if (evtype == "REMOVE") {
            return OrderRemove{ts, oid};
        }

        throw runtime_error("event_type invalide '" + evtype + "'");
    }
    catch (const exception &e) {
        throw runtime_error("MarketDataFeed ligne " + to_string(lineno) +
                            ": " + e.what() + " | contenu: " + line);
    }
}

optional<FeedEvent> MarketDataFeed::next_event() {
    string line;
    while (getline(file, line)) {
        lineno++;
        if (line.empty()) continue;
        if (line[0] == '#') continue;

        return parseLine(line);
    }
    done = true;
    return nullopt;
}
