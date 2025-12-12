#ifndef RIDE_H
#define RIDE_H

#include <bits/stdc++.h>
#include "Location.h"
using namespace std;

enum class RideStatus { ONGOING, COMPLETED, CANCELLED };

struct Ride {
    int id;
    int riderId;
    int driverId;
    double fare;
    Location startLoc;
    Location endLoc;
    RideStatus status;
    chrono::system_clock::time_point startTime;
    chrono::system_clock::time_point endTime;

    Ride() {}
    Ride(int i, int rid, int did, const Location& s,
         const Location& e, double f)
        : id(i), riderId(rid), driverId(did),
          fare(f), startLoc(s), endLoc(e),
          status(RideStatus::ONGOING) 
    {
        startTime = chrono::system_clock::now();
    }
};

#endif
