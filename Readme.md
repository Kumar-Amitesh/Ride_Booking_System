# 🚗 Ride Booking System in C++

A **ride hailing simulation project** implemented in **C++ (OOP + STL)**.
This project demonstrates core concepts such as classes, object composition, priority queues, real-world distance calculation, ride history tracking, rating and cancellation logic.

---

## ✨ Features

### 👥 Users

* **Rider**

  * Has a name, phone number, and current location.
  * Can request the *nearest available driver*.
  * Can update their location.
  * Can book, cancel, or complete rides.

* **Driver**

  * Has a name, phone number, current location.
  * Becomes unavailable when assigned a ride.
  * After ride is completed/cancelled, becomes available again.
  * Supports **rating system** (1–5 stars).

---

### 🗺️ Location System

Each location has:

* A **name**
* A **latitude**
* A **longitude**

Distance between two locations is computed using the **Haversine formula** (used in real map systems).

---

### 🚘 Ride Management

Each ride stores:

* Ride ID
* Rider ID & Driver ID
* Start and End Location
* Fare
* Start Timestamp & End Timestamp
* Ride Status: `ONGOING`, `COMPLETED`, `CANCELLED`

The system maintains:

* **Active Rides**
* **Ride History** (completed + cancelled)

---

### 💵 Fare System

Fare is calculated as:

```
fare = baseFare + perKm * distance_km
```

Defaults:

```
baseFare  = 30 INR  
perKm     = 10 INR  
cancelFee = 20 INR  
```

---

### 🔍 Nearest Driver Matching

Uses:

```cpp
priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>>
```

This ensures the driver with **minimum distance** is selected.

---

### 📜 Available CLI Menu Options

```
1. List drivers
2. List riders
3. Add driver
4. Add rider
5. Request nearest driver (create a ride)
6. Complete a ride
7. Cancel a ride
8. List active rides
9. List ride history
10. Rate a driver
11. Update rider location
0. Exit
```

---

## 🛠️ Technologies / Concepts Used

| Concept                        | Usage                                              |
| ------------------------------ | -------------------------------------------------- |
| **C++ OOP**                    | Classes: Location, Driver, Rider, Ride, RideSystem |
| **STL Containers**             | map, vector, priority_queue                        |
| **Polymorphism / Composition** | Ride contains Location, Rider/Driver IDs           |
| **Time Handling**              | chrono library                                     |
| **Distance Calculation**       | Haversine formula                                  |
| **CLI System**                 | Menu-driven interaction                            |

---

## 📂 Project Structure

```
Ride_Booking_System/
├─ include/
│  ├─ Location.h
│  ├─ Driver.h
│  ├─ Rider.h
│  ├─ Ride.h
│  └─ RideSystem.h
├─ src/
│  ├─ RideSystem.cpp
│  └─ main.cpp
```

---

## 🧪 Sample Seeded Data

The program pre-loads sample **Indian city locations**:

**Drivers**

* Rahul – Vellore
* Sana – Chennai
* Vikram – Bangalore
* Maya – Hyderabad

**Riders**

* Amit – Vellore College
* Neha – Anna Nagar

---

## ▶️ How to Compile & Run

### **Step 1: Compile**

```bash
g++ src/main.cpp src/RideSystem.cpp -I include -o app
```

### **Step 2: Run**

```bash
./app
```

---

## 📘 Example Workflow

### Rider books a ride:

1. Rider selects option **5**
2. System recommends nearest driver
3. Rider enters destination
4. Ride is created with estimated fare
5. Later user can:

   * Complete the ride
   * Cancel the ride

### Completing a ride

Option **6** → Fare is recalculated using start→end distance.

### Cancelling a ride

Option **7** → Cancellation fee applied.

---

## 📚 OOP Design Overview

### Class Diagram 

```
+-------------+       +-------------+       +-------------+
|   Rider     |       |   Driver    |       |   Location  |
+-------------+       +-------------+       +-------------+
| id          |       | id          |       | name        |
| name        |       | name        |       | latitude    |
| phone       |       | phone       |       | longitude   |
| location    |       | location    |       +-------------+
+-------------+       +-------------+
        \                      /
         \                    /
          \                  /
           \                /
             +---------------------------+
             |        Ride              |
             +---------------------------+
             | rideId                   |
             | riderId, driverId        |
             | startLoc, endLoc         |
             | fare, status             |
             +---------------------------+
```

---

## 🧾 Future Improvements

* Add file-based persistence (save drivers/riders/history to JSON/CSV)
* Add admin dashboard
* Add multi-driver selection (sort top 3 nearest)


