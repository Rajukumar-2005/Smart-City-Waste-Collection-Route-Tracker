// Smart City Waste Collection Route Tracker
// Single-file version: Stack<T> (dynamic array, no STL containers) + Bin + simulation.
// Compile: g++ -std=c++11 -o waste_tracker main.cpp

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <stdexcept>

using namespace std;

// ---------- Custom exceptions ----------
class StackOverflowException : public std::runtime_error {
public:
    StackOverflowException() : std::runtime_error("Stack Overflow: stack is full, cannot push.") {}
};

class StackUnderflowException : public std::runtime_error {
public:
    StackUnderflowException() : std::runtime_error("Stack Underflow: stack is empty, cannot pop/peek.") {}
};

// ---------- Generic Stack built on a dynamic array (no STL containers) ----------
template <typename T>
class Stack {
private:
    T*  data;       // dynamically allocated array
    int topIndex;   // index of top element (-1 when empty)
    int capacity;   // maximum number of elements

public:
    // Constructor: allocates memory on heap
    explicit Stack(int cap = 10) : data(nullptr), topIndex(-1), capacity(cap) {
        if (cap <= 0) throw std::invalid_argument("Stack capacity must be positive.");
        data = new T[capacity];
    }

    // Copy constructor (deep copy)
    Stack(const Stack& other) : data(new T[other.capacity]), topIndex(other.topIndex), capacity(other.capacity) {
        for (int i = 0; i <= topIndex; ++i) data[i] = other.data[i];
    }

    // Copy assignment operator (deep copy)
    Stack& operator=(const Stack& other) {
        if (this != &other) {
            T* newData = new T[other.capacity];
            for (int i = 0; i <= other.topIndex; ++i) newData[i] = other.data[i];
            delete[] data;
            data = newData;
            topIndex = other.topIndex;
            capacity = other.capacity;
        }
        return *this;
    }

    // Destructor: frees heap memory
    ~Stack() { delete[] data; }

    void push(const T& item) {
        if (isFull()) throw StackOverflowException();
        data[++topIndex] = item;
    }

    T pop() {
        if (isEmpty()) throw StackUnderflowException();
        return data[topIndex--];
    }

    const T& peek() const {
        if (isEmpty()) throw StackUnderflowException();
        return data[topIndex];
    }

    // Element at position i counted from the bottom (0 = bottom)
    const T& at(int i) const {
        if (i < 0 || i > topIndex) throw std::out_of_range("Index out of range.");
        return data[i];
    }

    bool isEmpty() const { return topIndex == -1; }
    bool isFull()  const { return topIndex == capacity - 1; }
    int  size()    const { return topIndex + 1; }
    int  getCapacity() const { return capacity; }
};

// Represents one smart garbage bin that reports its fill level
class Bin {
private:
    int         id;
    std::string location;
    int         fillLevel;   // percentage 0 - 100

public:
    Bin() : id(0), location(""), fillLevel(0) {}
    Bin(int id, const std::string& location, int fillLevel)
        : id(id), location(location), fillLevel(fillLevel) {}

    int getId() const { return id; }
    const std::string& getLocation() const { return location; }
    int getFillLevel() const { return fillLevel; }
};

void printBin(ostream& out, const Bin& b) {
    out << "Bin #" << setw(2) << setfill('0') << b.getId() << setfill(' ')
        << " | " << left << setw(22) << b.getLocation() << right
        << " | Fill: " << setw(3) << b.getFillLevel() << "%";
}

// Demonstrates the exceptions thrown by Stack<T>
void demonstrateExceptions() {
    cout << "\n--- Exception Handling Demo ---\n";
    Stack<int> small(2);
    try {
        small.push(1);
        small.push(2);
        small.push(3);                       // overflow
    } catch (const StackOverflowException& e) {
        cout << "Caught: " << e.what() << "\n";
    }
    try {
        Stack<int> empty(2);
        empty.pop();                         // underflow
    } catch (const StackUnderflowException& e) {
        cout << "Caught: " << e.what() << "\n";
    }
}

int main() {
    const int TOTAL = 10;

    // Sample data: bins report their fill levels
    Bin bins[TOTAL] = {
        Bin(1,  "Railway Station Road",  85),
        Bin(2,  "City Mall Gate",        45),
        Bin(3,  "Central Market",        92),
        Bin(4,  "Govt. Hospital",        70),
        Bin(5,  "Bus Stand",             30),
        Bin(6,  "Hawa Mahal Chowk",      66),
        Bin(7,  "University Campus",     15),
        Bin(8,  "Sector-5 Park",         58),
        Bin(9,  "Industrial Area",       99),
        Bin(10, "Lake View Colony",      61)
    };

    int threshold = 60;
    cout << "=== Smart City Waste Collection Route Tracker ===\n";
    cout << "Enter fill threshold % (default 60): ";
    int input;
    if (cin >> input && input >= 0 && input <= 100) threshold = input;
    cout << "Using threshold: " << threshold << "%\n\n";

    try {
        Stack<Bin> routeStack(TOTAL);      // bins still to be visited
        Stack<Bin> historyStack(TOTAL);    // bins already collected
        Stack<Bin> skippedStack(TOTAL);    // bins below threshold

        // Step 1: Check each bin. Push to route if above threshold. (reverse loop so Bin #1 is on top)
        for (int i = TOTAL - 1; i >= 0; --i) {
            if (bins[i].getFillLevel() > threshold) routeStack.push(bins[i]);
            else                                    skippedStack.push(bins[i]);
        }

        cout << "Bins on route : " << routeStack.size()   << "\n";
        cout << "Bins skipped  : " << skippedStack.size() << "\n\n";

        // Step 2: Open log file
        ofstream log("route_log.txt");
        if (!log) throw runtime_error("Could not open route_log.txt for writing.");

        log << "===== SMART CITY WASTE COLLECTION LOG =====\n";
        log << "Fill threshold: " << threshold << "%\n\n";
        log << "--- Collected Bins (in visiting order) ---\n";

        // Step 3: Truck visits bins -> pop from route, push to history
        cout << "--- Truck Collection Started ---\n";
        int stop = 1;
        while (!routeStack.isEmpty()) {
            Bin b = routeStack.pop();
            historyStack.push(b);
            cout << "Stop " << stop << ": Collected -> "; printBin(cout, b); cout << "\n";
            log  << "Stop " << stop << ": ";            printBin(log, b);  log  << "  [COLLECTED]\n";
            ++stop;
        }

        // Step 4: Skipped bins
        log << "\n--- Skipped Bins (below threshold) ---\n";
        cout << "\n--- Skipped Bins ---\n";
        while (!skippedStack.isEmpty()) {
            Bin b = skippedStack.pop();
            cout << "Skipped -> "; printBin(cout, b); cout << "\n";
            log  << "Skipped: ";   printBin(log, b);  log  << "  [SKIPPED]\n";
        }

        // Step 5: Summary
        log << "\n--- Summary ---\n";
        log << "Total bins     : " << TOTAL << "\n";
        log << "Collected      : " << historyStack.size() << "\n";
        log << "Skipped        : " << TOTAL - historyStack.size() << "\n";
        log.close();

        cout << "\nSummary: " << historyStack.size() << " collected, "
             << TOTAL - historyStack.size() << " skipped.\n";
        cout << "Log saved to route_log.txt\n";

        demonstrateExceptions();
    }
    catch (const StackOverflowException& e)  { cerr << "Error: " << e.what() << "\n"; return 1; }
    catch (const StackUnderflowException& e) { cerr << "Error: " << e.what() << "\n"; return 1; }
    catch (const exception& e)               { cerr << "Error: " << e.what() << "\n"; return 1; }

    return 0;
}