#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>

// #1 Fare strategy interface (Strategy pattern)
class FareStrategy {
public:
    virtual ~FareStrategy() = default;
    virtual double calculateFare(double distance) const = 0;
};

// #2 Concrete fare strategies
class StandardFare : public FareStrategy {
public:
    double calculateFare(double distance) const override {
        double baseRate = 1.5;
        double bookingFee = 1.0;
        return (baseRate * distance) + bookingFee;
    }
};

class PremiumFare : public FareStrategy {
public:
    double calculateFare(double distance) const override {
        double baseRate = 3.0;
        double multiplier = 1.4;
        double serviceFee = 3.0;
        return (baseRate * distance * multiplier) + serviceFee;
    }
};

// #3 Ride class (Composition: uses FareStrategy instead of inheritance)
class Ride {
private:
    int rideID;
    std::string pickupLocation;
    std::string dropoffLocation;
    double distance;
    std::shared_ptr<FareStrategy> fareStrategy;

public:
    Ride(int id, const std::string& pick, const std::string& drop, double dist,
         std::shared_ptr<FareStrategy> strategy)
        : rideID(id), pickupLocation(pick), dropoffLocation(drop),
          distance(dist), fareStrategy(strategy) {}

    double fare() const {
        return fareStrategy->calculateFare(distance);
    }

    void rideDetails() const {
        std::cout << "Ride ID: " << rideID << "\n"
                  << "  Pickup: " << pickupLocation << "\n"
                  << "  Dropoff: " << dropoffLocation << "\n"
                  << "  Distance: " << distance << "\n"
                  << "  Fare: $" << std::fixed << std::setprecision(2) << fare() << "\n";
    }

    int getRideID() const { return rideID; }
};

// #4 Driver class
class Driver {
private:
    int driverID;
    std::string name;
    double rating;
    std::vector<std::shared_ptr<Ride>> assignedRides;

public:
    Driver(int id, const std::string& nm, double rt = 5.0)
        : driverID(id), name(nm), rating(rt) {}

    void addRide(const std::shared_ptr<Ride>& ride) {
        assignedRides.push_back(ride);
    }

    void getDriverInfo() const {
        std::cout << "Driver ID: " << driverID << " | Name: " << name
                  << " | Rating: " << std::fixed << std::setprecision(2) << rating << "\n";
        std::cout << "  Assigned rides count: " << assignedRides.size() << "\n";
        for (const auto& r : assignedRides) {
            std::cout << "    - Ride " << r->getRideID() << " fare: $"
                      << std::fixed << std::setprecision(2) << r->fare() << "\n";
        }
    }
};

// #5 Rider class
class Rider {
private:
    int riderID;
    std::string name;
    std::vector<std::shared_ptr<Ride>> requestedRides;

public:
    Rider(int id, const std::string& nm) : riderID(id), name(nm) {}

    void requestRide(const std::shared_ptr<Ride>& ride) {
        requestedRides.push_back(ride);
    }

    void viewRides() const {
        std::cout << "Rider ID: " << riderID << " | Name: " << name << "\n";
        if (requestedRides.empty()) {
            std::cout << "  No rides requested yet.\n";
            return;
        }
        for (const auto& r : requestedRides) {
            r->rideDetails();
            std::cout << "------------------------\n";
        }
    }
};

// #6 Demonstration
int main() {
    Driver d1(101, "Alex Johnson", 4.87);
    Rider r1(201, "Priya Sharma");

    // Creating fare strategies
    auto standardFare = std::make_shared<StandardFare>();
    auto premiumFare = std::make_shared<PremiumFare>();

    // Creating rides using composition
    auto ride1 = std::make_shared<Ride>(1, "Downtown", "Airport", 12.3, standardFare);
    auto ride2 = std::make_shared<Ride>(2, "Mall", "University", 5.0, standardFare);
    auto ride3 = std::make_shared<Ride>(3, "Hotel", "Conference Center", 8.7, premiumFare);
    auto ride4 = std::make_shared<Ride>(4, "Home", "Cafe", 3.2, premiumFare);

    std::vector<std::shared_ptr<Ride>> allRides = {ride1, ride2, ride3, ride4};

    // Assign rides to driver
    d1.addRide(ride1);
    d1.addRide(ride3);

    // Rider requests rides
    r1.requestRide(ride1);
    r1.requestRide(ride2);
    r1.requestRide(ride3);

    // Show all rides
    std::cout << "=== Listing All Rides ===\n";
    for (const auto& r : allRides) {
        r->rideDetails();
        std::cout << "\n";
    }

    std::cout << "\n=== Driver Info ===\n";
    d1.getDriverInfo();

    std::cout << "\n=== Rider Ride History ===\n";
    r1.viewRides();

    double totalRevenue = 0.0;
    for (const auto& r : allRides) {
        totalRevenue += r->fare();
    }
    std::cout << "\nTotal revenue from all rides: $" << std::fixed << std::setprecision(2)
              << totalRevenue << "\n";

    return 0;
}
