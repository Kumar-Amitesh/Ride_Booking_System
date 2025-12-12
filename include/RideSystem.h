#ifndef RIDESYSTEM_H
#define RIDESYSTEM_H

#include <bits/stdc++.h>
#include "Driver.h"
#include "Rider.h"
#include "Ride.h"
using namespace std;

class RideSystem {
private:
    map<int, Driver> drivers;
    map<int, Rider> riders;
    map<int, Ride> activeRides;
    vector<Ride> rideHistory;

    int nextDriverId = 1;
    int nextRiderId = 1;
    int nextRideId = 1;

    const double baseFare = 30.0;
    const double perKm = 10.0;
    const double cancellationFee = 20.0;

public:
    RideSystem();

    int addDriver(const string&, const string&, const Location&);
    int addRider(const string&, const string&, const Location&);
    int findNearestDriver(int riderId);
    int createRide(int riderId, int driverId, const Location& destination);

    bool completeRide(int rideId);
    bool cancelRide(int rideId);
    bool rateDriver(int driverId, int rating);
    bool updateRiderLocation(int riderId, const Location& loc);

    void listDrivers() const;
    void listRiders() const;
    void listActiveRides() const;
    void listRideHistory() const;

    bool hasDriver(int id) const;
    bool hasRider(int id) const;
    bool hasActiveRide(int id) const;

    void seedSampleData();
};

#endif
