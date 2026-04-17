# 🚗 Parking Lot System Design (FAANG-Level) — README

---

## 🧠 Overview

This project builds a **scalable Parking Lot System** using Object-Oriented Design principles derived from first principles.

We moved from:

> ❌ Procedural, fragile logic
> to
> ✅ Modular, extensible, and interview-ready system

---

## 🔥 Why This Design Exists

### ❌ Naive Approach Problems

* Arrays + strings ("empty")
* No real-world modeling
* Hard to extend (bikes, trucks, EVs)
* O(n) operations everywhere
* No control over invalid states

---

## 🎯 Final Goal

Design a system that is:

* ✅ Scalable
* ✅ Extensible
* ✅ Maintainable
* ✅ Interview-ready

---

# 🧱 Core Components

---

## 🚗 1. Vehicle

### Responsibility:

Represents a real-world vehicle.

### Attributes:

* `number` → Unique identifier
* `size` → Required slot size
* `isElectric` → EV requirement

```cpp
enum Size { SMALL, MEDIUM, LARGE };

class Vehicle {
public:
    string number;
    Size size;
    bool isElectric;
};
```

---

## 🧱 2. Slot

### Responsibility:

Represents a parking slot and enforces its own rules.

### Owns:

* Slot size
* EV support
* Occupancy state
* Parked vehicle

---

### Key Methods:

#### ✅ `canFit(vehicle)`

Checks:

* Is slot free?
* Size compatibility
* EV compatibility

#### ✅ `park(vehicle)`

* Validates internally
* Prevents invalid state

#### ✅ `remove()`

* Clears slot safely

---

### 🔑 Key Insight

> Slot protects its own invariants — never trust external logic.

---

## 🧠 3. Strategy (Allocation Logic)

### Responsibility:

Decides **which slot to choose**

---

### Interface:

```cpp
class ParkingStrategy {
public:
    virtual Slot* findSlot(vector<Slot>& slots, Vehicle* vehicle) = 0;
};
```

---

### Example: First Fit

```cpp
class FirstFitStrategy : public ParkingStrategy {
public:
    Slot* findSlot(vector<Slot>& slots, Vehicle* vehicle) {
        for (auto &slot : slots) {
            if (slot.canFit(vehicle)) {
                return &slot;
            }
        }
        return nullptr;
    }
};
```

---

### 🔑 Key Insight

> Strategy decides.
> It NEVER modifies system state.

---

## 🏢 4. ParkingLot (System Brain)

### Responsibility:

* Coordinates everything
* Maintains global state
* Ensures system consistency

---

### Owns:

* All slots
* Strategy (via reference)
* Global vehicle map

```cpp
unordered_map<string, Slot*> vehicleMap;
```

---

## ⚡ Why vehicleMap?

| Problem           | Solution             |
| ----------------- | -------------------- |
| Duplicate parking | Check map            |
| Slow unpark       | O(1) lookup          |
| No global state   | Centralized tracking |

---

---

# 🔄 System Flow

---

## 🚗 parkVehicle(vehicle)

```text
1. Check if vehicle already exists → reject
2. Ask strategy → findSlot
3. If slot found:
       slot.park(vehicle)
       vehicleMap[vehicle] = slot
4. Else → reject
```

---

## 🚗 unparkVehicle(vehicleNumber)

```text
1. Lookup in vehicleMap (O(1))
2. slot.remove()
3. remove from map
```

---

# ⚔️ Design Principles (Derived)

---

## 🔒 Encapsulation

> Objects protect their own state

✔ Slot validates internally
❌ No external modification allowed

---

## 🧠 Separation of Concerns

| Component  | Role         |
| ---------- | ------------ |
| Slot       | Validation   |
| Strategy   | Decision     |
| ParkingLot | Coordination |

---

## 🔄 Open/Closed Principle

> Open for extension, closed for modification

✔ Add new strategy without changing existing code

---

## 🔗 Low Coupling

* ParkingLot doesn’t know Slot internals
* Strategy doesn’t modify state

---

# 🧠 Reference vs Pointer (Important)

---

## ✅ Reference

```cpp
ParkingStrategy& strategy;
```

Use when:

* Always required
* No null
* No ownership

---

## ⚠️ Pointer

```cpp
ParkingStrategy* strategy;
```

Use when:

* Optional dependency
* Can be null

---

## 🔑 Rule

| Case                 | Use       |
| -------------------- | --------- |
| Mandatory dependency | Reference |
| Optional dependency  | Pointer   |

---

# 💣 Common Mistakes Avoided

---

❌ Slot deciding allocation
❌ Strategy modifying system state
❌ ParkingLot becoming God class
❌ No global tracking
❌ Using strings for state

---

# 🧪 Example Usage

---

```cpp
FirstFitStrategy strategy;
ParkingLot lot(10, strategy);

Vehicle v1("KA01", SMALL, false);
Vehicle v2("KA02", LARGE, true);

lot.parkVehicle(&v1);
lot.parkVehicle(&v2);

lot.unparkVehicle("KA01");
```

---

# ⚠️ Current Limitations

System currently assumes:

* Single floor
* No entry/exit gates
* No time tracking
* No pricing

---

# 🚀 Next Extensions (FAANG-Level)

---

## 🏢 Multi-Floor System

* ParkingLot → Floors → Slots

---

## 🚪 Entry Gate

* Assign slot
* Generate ticket

---

## 🚪 Exit Gate

* Calculate price
* Free slot

---

## 🎟 Ticket System

* Vehicle
* Slot
* Entry time

---

## 💰 Pricing Strategy

* Hourly pricing
* Vehicle-based pricing

---

# 🧠 Key Takeaways

---

> “Objects should protect their own invariants.”

> “Decision and execution must be separated.”

> “Global problems need global state.”

> “Inject behavior, don’t hardcode it.”

> “Ownership and usage are different.”

---

# 🎯 Final One-Liner

> A modular parking system with encapsulated slot logic, pluggable allocation strategies, and centralized state management ensuring scalability and consistency.

---

# ✅ You Should Now Be Able To Explain:

* Why Strategy is needed
* Why Slot has `canFit()`
* Why `vehicleMap` exists
* Why ParkingLot is orchestrator
* How to extend without breaking code

---

🔥 If you can explain this clearly → you're operating at FAANG-level LLD thinking.

---
