#include <iostream>
#include <vector>
#include <string>

// -----------------------------
// Base Ride Class
// -----------------------------
class Ride {
protected:
    int rideID;
    std::string pickupLocation;
    std::string dropoffLocation;
    double distance;

public:
    Ride(int id, const std::string& pickup,
         const std::string& dropoff, double dist)
        : rideID(id), pickupLocation(pickup),
          dropoffLocation(dropoff), distance(dist) {}

    virtual double fare() const {
        return distance * 2.0;
    }

    virtual void rideDetails() const {
        std::cout << "Ride ID: " << rideID
                  << " | Pickup: " << pickupLocation
                  << " | Dropoff: " << dropoffLocation
                  << " | Distance: " << distance
                  << " miles | Fare: $" << fare()
                  << std::endl;
    }

    virtual ~Ride() {}
};

// -----------------------------
// StandardRide
// -----------------------------
class StandardRide : public Ride {
public:
    StandardRide(int id, const std::string& pickup,
                 const std::string& dropoff, double dist)
        : Ride(id, pickup, dropoff, dist) {}

    double fare() const override {
        return distance * 2.0;
    }
};

// -----------------------------
// PremiumRide
// -----------------------------
class PremiumRide : public Ride {
public:
    PremiumRide(int id, const std::string& pickup,
                const std::string& dropoff, double dist)
        : Ride(id, pickup, dropoff, dist) {}

    double fare() const override {
        return distance * 3.5;
    }
};

// -----------------------------
// Driver Class
// -----------------------------
class Driver {
private:
    int driverID;
    std::string name;
    double rating;
    std::vector<Ride*> assignedRides;

public:
    Driver(int id, const std::string& n, double r)
        : driverID(id), name(n), rating(r) {}

    void addRide(Ride* ride) {
        assignedRides.push_back(ride);
    }

    void getDriverInfo() const {
        std::cout << "\nDriver: " << name
                  << " | Rating: " << rating << std::endl;
        for (const auto& ride : assignedRides) {
            ride->rideDetails();
        }
    }
};

// -----------------------------
// Rider Class
// -----------------------------
class Rider {
private:
    int riderID;
    std::string name;
    std::vector<Ride*> requestedRides;

public:
    Rider(int id, const std::string& n)
        : riderID(id), name(n) {}

    void requestRide(Ride* ride) {
        requestedRides.push_back(ride);
    }

    void viewRides() const {
        std::cout << "\nRider: " << name << std::endl;
        for (const auto& ride : requestedRides) {
            ride->rideDetails();
        }
    }
};

// -----------------------------
// Main Program
// -----------------------------
int main() {
    Ride* r1 = new StandardRide(1, "Campus", "Mall", 5.0);
    Ride* r2 = new PremiumRide(2, "Airport", "Hotel", 10.0);

    Driver driver(101, "Alex", 4.9);
    driver.addRide(r1);
    driver.addRide(r2);

    Rider rider(201, "Jordan");
    rider.requestRide(r1);
    rider.requestRide(r2);

    std::cout << "--- Driver Info ---";
    driver.getDriverInfo();

    std::cout << "\n--- Rider Info ---";
    rider.viewRides();

    delete r1;
    delete r2;
    return 0;
}
