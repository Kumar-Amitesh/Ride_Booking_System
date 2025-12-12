#include "../include/RideSystem.h"

RideSystem::RideSystem() {}

int RideSystem::addDriver(const string& name, const string& phone, const Location& loc) {
    int id = nextDriverId++;
    drivers[id] = Driver(id, name, phone, loc);
    return id;
}

int RideSystem::addRider(const string& name, const string& phone, const Location& loc) {
    int id = nextRiderId++;
    riders[id] = Rider(id, name, phone, loc);
    return id;
}

void RideSystem::listDrivers() const {
    cout << "Drivers:\n";
    for (auto &p : drivers) {
        const Driver &d = p.second;
        cout << "ID: " << d.id << " | " << d.name
             << " | phone: " << d.phone
             << " | loc: " << d.loc.toString()
             << " | available: " << (d.available ? "yes" : "no")
             << " | avg rating: ";
        if (d.ratingCount == 0) cout << "n/a\n";
        else cout << fixed << setprecision(2) << d.getAvgRating() << "\n";
    }
}

void RideSystem::listRiders() const {
    cout << "Riders:\n";
    for (auto &p : riders) {
        const Rider &r = p.second;
        cout << "ID: " << r.id << " | " << r.name
             << " | phone: " << r.phone
             << " | loc: " << r.loc.toString() << "\n";
    }
}

int RideSystem::findNearestDriver(int riderId) {
    auto it = riders.find(riderId);
    if (it == riders.end()) return -1;
    const Location &src = it->second.loc;

    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;

    for (auto &p : drivers) {
        const Driver &d = p.second;
        if (!d.available) continue;
        pq.push({src.distanceTo(d.loc), d.id});
    }

    return pq.empty() ? -1 : pq.top().second;
}

int RideSystem::createRide(int riderId, int driverId, const Location& destination) {
    if (!hasRider(riderId) || !hasDriver(driverId)) return -1;
    if (!drivers[driverId].available) return -1;

    Location start = riders[riderId].loc;
    double distance = start.distanceTo(destination);
    double fareEstimate = baseFare + perKm * distance;

    drivers[driverId].available = false;

    int rideId = nextRideId++;
    activeRides[rideId] = Ride(rideId, riderId, driverId, start, destination, fareEstimate);

    return rideId;
}

bool RideSystem::completeRide(int rideId) {
    auto it = activeRides.find(rideId);
    if (it == activeRides.end()) return false;

    Ride ride = it->second;
    double distance = ride.startLoc.distanceTo(ride.endLoc);
    ride.fare = baseFare + perKm * distance;
    ride.status = RideStatus::COMPLETED;
    ride.endTime = chrono::system_clock::now();

    drivers[ride.driverId].available = true;
    rideHistory.push_back(ride);
    activeRides.erase(it);

    return true;
}

bool RideSystem::cancelRide(int rideId) {
    auto it = activeRides.find(rideId);
    if (it == activeRides.end()) return false;

    Ride ride = it->second;
    ride.fare = cancellationFee;
    ride.status = RideStatus::CANCELLED;
    ride.endTime = chrono::system_clock::now();

    drivers[ride.driverId].available = true;
    rideHistory.push_back(ride);
    activeRides.erase(it);

    return true;
}

bool RideSystem::rateDriver(int driverId, int rating) {
    if (rating < 1 || rating > 5) return false;
    if (!hasDriver(driverId)) return false;

    drivers[driverId].ratingSum += rating;
    drivers[driverId].ratingCount++;

    return true;
}

bool RideSystem::updateRiderLocation(int riderId, const Location& loc) {
    if (!hasRider(riderId)) return false;
    riders[riderId].loc = loc;
    return true;
}

void RideSystem::listActiveRides() const {
    if (activeRides.empty()) {
        cout << "No active rides.\n";
        return;
    }
    for (auto& p : activeRides) {
        const Ride& r = p.second;
        cout << "Ride " << r.id << " | Driver " << r.driverId
             << " | Rider " << r.riderId << "\n";
    }
}

void RideSystem::listRideHistory() const {
    if (rideHistory.empty()) {
        cout << "No history.\n";
        return;
    }
    for (const Ride& r : rideHistory) {
        cout << "Ride " << r.id << " | Fare: " << r.fare << "\n";
    }
}

bool RideSystem::hasDriver(int id) const { return drivers.count(id); }
bool RideSystem::hasRider(int id) const { return riders.count(id); }
bool RideSystem::hasActiveRide(int id) const { return activeRides.count(id); }

void RideSystem::seedSampleData() {
    addDriver("Rahul", "999900001", Location("Vellore", 12.9165, 79.1325));
    addDriver("Sana",  "999900002", Location("Chennai", 13.0827, 80.2707));
    addDriver("Vikram","999900003", Location("Bangalore", 12.9716, 77.5946));
    addDriver("Maya",  "999900004", Location("Hyderabad", 17.3850, 78.4867));

    addRider("Amit", "88881111", Location("Vellore College", 12.9160, 79.1350));
    addRider("Neha", "88882222", Location("Anna Nagar", 13.0621, 80.2231));
}
