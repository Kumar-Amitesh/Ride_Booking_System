#ifndef RIDER_H
#define RIDER_H

#include <bits/stdc++.h>
#include "Location.h"
using namespace std;

struct Rider {
    int id;
    string name;
    string phone;
    Location loc;

    Rider() {}
    Rider(int i, string n, string p, const Location& l)
        : id(i), name(n), phone(p), loc(l) {}
};

#endif
