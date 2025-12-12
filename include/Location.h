#ifndef LOCATION_H
#define LOCATION_H

#include <bits/stdc++.h>
using namespace std;

struct Location {
    string name;
    double lat;
    double lon;

    Location() : name(""), lat(0), lon(0) {}
    Location(string n, double la, double lo) : name(n), lat(la), lon(lo) {}

    static double toRad(double deg) { return deg * M_PI / 180.0; }

    double distanceTo(const Location& other) const {
        double R = 6371.0;
        double dLat = toRad(other.lat - lat);
        double dLon = toRad(other.lon - lon);

        double a = sin(dLat/2)*sin(dLat/2) +
                   cos(toRad(lat))*cos(toRad(other.lat)) *
                   sin(dLon/2)*sin(dLon/2);
        double c = 2 * atan2(sqrt(a), sqrt(1-a));
        return R * c;
    }

    string toString() const {
        ostringstream ss;
        ss << name << " (" << fixed << setprecision(5)
           << lat << "," << lon << ")";
        return ss.str();
    }
};

#endif
