#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Trip {
    static int tripCounter;
    int tripID;
    string route;
    double earnings;
public:
    Trip(string r, double e) : route(r), earnings(e), tripID(++tripCounter) {}
    int getID() const { return tripID; }
    string getRoute() const { return route; }
    double getEarnings() const { return earnings; }
};
int Trip::tripCounter = 1000;

class Driver {
    string name;
    double balance;
public:
    Driver(string n = "", double initialBal = 0.0) : name(n), balance(initialBal) {}
    Driver& operator+=(const Trip& t) {
        if (t.getEarnings() < 0) throw "Trip earnings cannot be negative!";
        balance += t.getEarnings();
        return *this;
    }
    Driver& operator-=(double amount) {
        if (amount < 0) throw "Deduction amount cannot be negative!";
        if (amount > balance) throw "Insufficient balance! Cannot settle beyond balance.";
        balance -= amount;
        return *this;
    }
    string getName() const { return name; }
    double getBalance() const { return balance; }
};