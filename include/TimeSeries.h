#ifndef TIMESERIES_H
#define TIMESERIES_H

#include <vector>
#include <cmath>
#include <stdexcept>

// template pour stocker une fenetre glissante
// on l a fait en td
template <typename T>
class TimeSeries {
public:
    TimeSeries(int maxSize) : _maxSize(maxSize) {}

    void add(T val) {
        _data.push_back(val);
        if ((int)_data.size() > _maxSize)
            _data.erase(_data.begin());
    }

    T mean() const {
        T s = 0;
        for (auto &v : _data) s += v;
        return s / (T)_data.size();
    }

    T stddev() const {
        if (_data.size() < 2) return 0;
        T m = mean();
        T ss = 0;
        for (auto &v : _data) {
            T d = v - m;
            ss += d*d;
        }
        return std::sqrt(ss / (T)(_data.size() - 1));
    }

    bool isFull() const { return (int)_data.size() >= _maxSize; }
    int size() const { return _data.size(); }

private:
    std::vector<T> _data;
    int _maxSize;
};

#endif
