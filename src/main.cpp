#include <iostream>
#include <limits>
#include "../include/RideSystem.h"

using namespace std;

void printMenu() {
    cout << "\n--- Ride System Menu ---\n";
    cout << "1. List drivers\n";
    cout << "2. List riders\n";
    cout << "3. Add driver\n";
    cout << "4. Add rider\n";
    cout << "5. Rider request nearest driver (create ride)\n";
    cout << "6. Complete a ride\n";
    cout << "7. Cancel a ride\n";
    cout << "8. List active rides\n";
    cout << "9. List ride history\n";
    cout << "10. Rate a driver\n";
    cout << "11. Update rider location\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main() {
    RideSystem rs;
    rs.seedSampleData();

    while (true) {
        printMenu();
        int opt;
        if (!(cin >> opt)) break;
        if (opt == 0) { cout << "Goodbye!\n"; break; }

        if (opt == 1) {
            rs.listDrivers();
        } else if (opt == 2) {
            rs.listRiders();
        } else if (opt == 3) {
            string name, phone;
            string locName; double lat, lon;
            cout << "Driver name: "; cin >> ws; getline(cin, name);
            cout << "Phone: "; cin >> phone;
            cout << "Location name: "; cin >> ws; getline(cin, locName);
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            int id = rs.addDriver(name, phone, Location(locName, lat, lon));
            cout << "Driver added with ID " << id << "\n";
        } else if (opt == 4) {
            string name, phone;
            string locName; double lat, lon;
            cout << "Rider name: "; cin >> ws; getline(cin, name);
            cout << "Phone: "; cin >> phone;
            cout << "Location name: "; cin >> ws; getline(cin, locName);
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            int id = rs.addRider(name, phone, Location(locName, lat, lon));
            cout << "Rider added with ID " << id << "\n";
        } else if (opt == 5) {
            int riderId;
            cout << "Rider ID: "; cin >> riderId;
            if (!rs.hasRider(riderId)) { cout << "No such rider\n"; continue; }
            int driverId = rs.findNearestDriver(riderId);
            if (driverId == -1) {
                cout << "No available drivers nearby.\n";
                continue;
            }
            cout << "Nearest available driver ID: " << driverId << "\n";
            // Get destination details from rider
            string destName; double dlat, dlon;
            cout << "Enter destination name: "; cin >> ws; getline(cin, destName);
            cout << "Destination latitude: "; cin >> dlat;
            cout << "Destination longitude: "; cin >> dlon;
            cout << "Confirm booking? (y/n): ";
            char c; cin >> c;
            if (c == 'y' || c == 'Y') {
                int rideId = rs.createRide(riderId, driverId, Location(destName, dlat, dlon));
                if (rideId == -1) cout << "Failed to create ride.\n";
                else cout << "Ride created with ID " << rideId << ". Use menu to complete or cancel the ride later.\n";
            } else {
                cout << "Booking cancelled by user.\n";
            }
        } else if (opt == 6) {
            int rideId;
            cout << "Ride ID to complete: "; cin >> rideId;
            if (!rs.hasActiveRide(rideId)) { cout << "No such active ride.\n"; continue; }
            if (!rs.completeRide(rideId)) cout << "Failed to complete ride.\n";
        } else if (opt == 7) {
            int rideId;
            cout << "Ride ID to cancel: "; cin >> rideId;
            if (!rs.hasActiveRide(rideId)) { cout << "No such active ride.\n"; continue; }
            if (!rs.cancelRide(rideId)) cout << "Failed to cancel ride.\n";
        } else if (opt == 8) {
            rs.listActiveRides();
        } else if (opt == 9) {
            rs.listRideHistory();
        } else if (opt == 10) {
            int driverId; int rating;
            cout << "Driver ID: "; cin >> driverId;
            cout << "Rating (1-5): "; cin >> rating;
            if (!rs.rateDriver(driverId, rating)) cout << "Failed to rate. Check driver ID or rating value.\n";
        } else if (opt == 11) {
            int riderId; string locName; double lat, lon;
            cout << "Rider ID: "; cin >> riderId;
            cout << "Location name: "; cin >> ws; getline(cin, locName);
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            if (rs.updateRiderLocation(riderId, Location(locName, lat, lon))) cout << "Location updated.\n";
            else cout << "No such rider.\n";
        } else {
            cout << "Invalid option.\n";
        }
    }
    return 0;
}