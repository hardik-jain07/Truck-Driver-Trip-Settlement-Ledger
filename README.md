## DRIVER SETTLEMENT SYSTEM
========================

A menu-driven C++ console application that manages driver accounts, records
trip earnings, applies deductions and settlements, and keeps a permanent
transaction ledger in a text file.

## OBJECTIVE
---------
To demonstrate core Object-Oriented Programming concepts in C++ through a
practical payout system for drivers:

  - Classes and encapsulation
  - Static data members
  - Operator overloading (+= and -=)
  - Exception handling (try / throw / catch)
  - File handling (ofstream / ifstream)


FEATURES
--------
1. Add Driver       - Register a new driver (up to 50).
2. Add Trip (+=)    - Record a trip for a driver; earnings are added to the
                      driver's balance.
3. Deduct (-=)      - Deduct a fine or deduction from the driver's balance.
4. Settle (-=)      - Pay out a final settlement from the driver's balance.
5. Statement        - Display the full settlement ledger from the file.
6. Exit             - Close the program.


PROJECT STRUCTURE
-----------------
Class: Trip
  - Stores one trip: trip ID, route, earnings.
  - Static counter (starts at 1000) gives every trip a unique ID
    (first trip = 1001).

Class: Driver
  - Stores driver name and balance.
  - operator+=(const Trip&)  : credits trip earnings.
  - operator-=(double)       : debits an amount.
  - Throws an exception on negative earnings, negative amounts, or
    insufficient balance.

Class: SettlementLedger
  - Handles file operations on "settlement_ledger.txt".
  - logTransaction() : appends one record to the file.
  - printStatement() : reads and displays all records.

Function: main()
  - Menu loop that connects all classes.
  - A single try/catch block handles every exception thrown by the system.


REQUIREMENTS
------------
  - A C++ compiler supporting C++11 or later (g++, MinGW, MSVC, Clang)
  - Any OS: Windows, Linux or macOS




SAMPLE RUN
----------
1. Choose 1 -> Enter name "Ravi"          -> Driver added! ID: 0
2. Choose 2 -> ID 0, Route "Jaipur-Delhi",
               Earnings 5000              -> Trip #1001 added!
3. Choose 3 -> ID 0, Amount 500           -> Deduction/Fine processed!
               (Balance = 4500)
4. Choose 4 -> ID 0, Amount 6000          -> [EXCEPTION]: Insufficient
                                             balance! Cannot settle beyond
                                             balance.
5. Choose 5 -> Prints the ledger statement.


OUTPUT FILE
-----------
settlement_ledger.txt is created automatically in the program's folder.
Records are appended, so earlier history is never erased. Example:



EXCEPTIONS HANDLED
------------------
  - Trip earnings cannot be negative
  - Deduction amount cannot be negative
  - Insufficient balance (settlement/deduction exceeds balance)
  - Maximum driver limit reached (50)
  - No drivers registered yet
  - Invalid Driver ID
  - Error opening ledger file for writing


KNOWN LIMITATIONS
-----------------
  - Driver balances are held in memory only; after exit only the ledger
    text remains, so drivers must be re-added on restart.
  - Fixed capacity of 50 drivers (a std::vector would remove this limit).
  - Non-numeric input where a number is expected can cause an input loop
    (needs cin.clear() and cin.ignore() handling).
  - A trip ID is consumed even if the trip is rejected for negative earnings.
  - Amounts in the ledger show six decimal places because of to_string().


FUTURE IMPROVEMENTS
-------------------
  - Save and load driver data from a file so balances persist.
  - Replace the fixed array with std::vector.
  - Use std::runtime_error instead of throwing string literals.
  - Add input validation and formatted currency output.
  - Add inheritance (e.g., different driver types) and polymorphism.

AUTHOR
------
Hardik Kumar Jain
RTU Roll No.: 25EACCA037
B.Tech CSAI  2025-2029
Arya College of Engineering, Jaipur

