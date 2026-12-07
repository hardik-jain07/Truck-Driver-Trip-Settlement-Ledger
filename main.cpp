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

class SettlementLedger {
    string filename;
public:
    SettlementLedger(string file) : filename(file) {
        ofstream(filename, ios::app).close();
    }
    void logTransaction(const string& record) {
        ofstream outFile(filename, ios::app);
        if (!outFile) throw "Error opening file for writing!";
        outFile << record << endl;
    }
    void printStatement() {
        ifstream inFile(filename);
        if (!inFile) { cout << "No statement records found.\n"; return; }
        cout << "\n========== DRIVER SETTLEMENT STATEMENT ==========\n";
        string line;
        while (getline(inFile, line)) cout << line << endl;
        cout << "=================================================\n";
    }
};

int main() 
{
    Driver drivers[50];
    int driverCount = 0, choice;
    SettlementLedger ledger("settlement_ledger.txt");

    while (true) 
    {
        cout << "\n1. Add Driver  \n2. Add Trip (+=)  \n3. Deduct (-=)  \n4. Settle (-=)  \n5. Statement  \n6. Exit\nEnterChoice: ";
        cin >> choice;
        try {
            if (choice == 1)
             {
                if (driverCount >= 50) throw "Maximum driver limit reached!";
                string name;
                cout << "Driver Name: ";
                cin.ignore();
                getline(cin, name);
                drivers[driverCount] = Driver(name);
                ledger.logTransaction("Driver Registered: " + name);
                cout << "Driver added! ID: " << driverCount++ << "\n";
            } else if (choice >= 2 && choice <= 4) {
                if (driverCount == 0) throw "No drivers registered yet!";
                for (int i = 0; i < driverCount; i++)
                    cout << i << ". " << drivers[i].getName() << " (Bal: Rs " << drivers[i].getBalance() << ")\n";
                int idx;
                cout << "Select Driver ID: ";
                cin >> idx;
                if (idx < 0 || idx >= driverCount) throw "Invalid Driver ID!";
                
                if (choice == 2) {
                    string route;
                    double pay;
                    cout << "Route: ";
                    cin.ignore();
                    getline(cin, route);
                    cout << "Earnings: Rs ";
                    cin >> pay;
                    Trip t(route, pay);
                    drivers[idx] += t;
                    ledger.logTransaction("Driver: " + drivers[idx].getName() + " | Trip #" + to_string(t.getID()) + " [" + route + "] +Rs " + to_string(pay));
                    cout << "Trip #" << t.getID() << " added!\n";
                }   
                else 
                {
                    double amt;
                    string label = (choice == 3) ? "Deduction/Fine" : "Final Settlement";
                    cout << label << " Amount: Rs ";
                    cin >> amt;
                    drivers[idx] -= amt;
                    ledger.logTransaction("Driver: " + drivers[idx].getName() + " | " + label + ": -Rs " + to_string(amt) + " | Bal: Rs " + to_string(drivers[idx].getBalance()));
                    cout << label << " processed!\n";
                }
            } else if (choice == 5) {
                ledger.printStatement();
            } else if (choice == 6) {
                break;
            } else {
                cout << "Invalid choice.\n";
            }
        } catch (const char* msg) {
            cout << "\n[EXCEPTION]: " << msg << endl;
        }
    }
    return 0;
}
