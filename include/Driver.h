#ifndef DRIVER_H
#define DRIVER_H

#include <bits/stdc++.h>
#include "Location.h"
using namespace std;

struct Driver {
    int id;
    string name;
    string phone;
    Location loc;
    bool available;
    double ratingSum;
    int ratingCount;

    Driver() {}
    Driver(int i, string n, string p, const Location& l)
        : id(i), name(n), phone(p), loc(l),
          available(true), ratingSum(0.0), ratingCount(0) {}

    double getAvgRating() const {
        return ratingCount ? ratingSum / ratingCount : 0.0;
    }
};

#endif
