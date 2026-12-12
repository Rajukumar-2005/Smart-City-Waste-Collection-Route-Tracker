# 🗑️ Smart City Waste Collection Route Tracker

A C++ console application that simulates a garbage-collection truck route in a smart city.
It uses a **custom generic `Stack<T>` class template** built on a **dynamic array** (no STL containers) to hold the route of bins to visit and the history of collected bins.

**Domain:** Smart City Services  
**Language:** C++ (C++11 or later)  
**Presented by:** Raju Kumar

---

## 📌 Problem Statement
Develop a tracker for garbage bins on a collection route. Bins report their fill levels; the truck visits only those above a threshold, and the route log is saved to a file.

## 🎯 Objective
Create a generic stack with dynamic memory and use it in a practical routing simulation.

## ✅ Key Features
- Generic `Stack<T>` class template using dynamic memory (`new[]` / `delete[]`)
- Bins above the fill threshold are pushed onto the **route stack**
- Collected bins are popped from the route stack and pushed onto the **history stack**
- Custom exceptions: `StackOverflowException` and `StackUnderflowException`
- Collection log (collected + skipped bins) saved to `route_log.txt`
- User can enter the fill threshold at runtime (default 60%)

## 🧠 OOP Concepts Used
| Concept | Where |
|---|---|
| Class Templates | `Stack<T>` in `Stack.h` |
| Dynamic Memory Allocation | `new T[capacity]` / `delete[] data` |
| Constructors | Default, parameterized, copy constructor |
| Destructor | `~Stack()` frees heap memory |
| Exception Handling | Overflow / underflow custom exceptions, `try-catch` in `main.cpp` |
| File Handling | `ofstream` writes `route_log.txt` |
| Encapsulation | `Bin` class with private data and getters |

## 📁 Project Structure
```
SmartCityWasteTracker/
├── Stack.h          # Generic Stack<T> + custom exceptions
├── Bin.h            # Bin class (id, location, fill level)
├── main.cpp         # Simulation logic
├── route_log.txt    # Sample output log
├── README.md
└── .gitignore
```

## ⚙️ How It Works
1. Each bin reports its fill level (%).
2. Bins with fill level **above** the threshold are pushed to the `routeStack`; others go to `skippedStack`.
3. The truck pops bins from `routeStack` one by one (collection).
4. Each collected bin is pushed to `historyStack`.
5. The full log is written to `route_log.txt`.

## ▶️ Build & Run
```bash
g++ -std=c++11 -o waste_tracker main.cpp
./waste_tracker          # Linux / macOS
waste_tracker.exe        # Windows
```

## 🖥️ Sample Output
```
=== Smart City Waste Collection Route Tracker ===
Enter fill threshold % (default 60): 60
Using threshold: 60%

Bins on route : 6
Bins skipped  : 4

--- Truck Collection Started ---
Stop 1: Collected -> Bin #01 | Railway Station Road   | Fill:  85%
Stop 2: Collected -> Bin #03 | Central Market         | Fill:  92%
Stop 3: Collected -> Bin #04 | Govt. Hospital         | Fill:  70%
Stop 4: Collected -> Bin #06 | Hawa Mahal Chowk       | Fill:  66%
Stop 5: Collected -> Bin #09 | Industrial Area        | Fill:  99%
Stop 6: Collected -> Bin #10 | Lake View Colony       | Fill:  61%

--- Skipped Bins ---
Skipped -> Bin #02 | City Mall Gate         | Fill:  45%
Skipped -> Bin #05 | Bus Stand              | Fill:  30%
Skipped -> Bin #07 | University Campus      | Fill:  15%
Skipped -> Bin #08 | Sector-5 Park          | Fill:  58%

Summary: 6 collected, 4 skipped.
Log saved to route_log.txt

--- Exception Handling Demo ---
Caught: Stack Overflow: stack is full, cannot push.
Caught: Stack Underflow: stack is empty, cannot pop/peek.
```

## 🚀 Future Improvements
- Read bin data from a file / sensors
- Shortest-path route optimisation
- Priority-based collection (fullest bins first)
- GUI / map view

## 👤 Author
**Raju Kumar**
