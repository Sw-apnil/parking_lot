# 🧪 `main()` Usage Guide — Parking Lot System

---

## 🧠 Purpose of `main()`

The `main()` function acts as a **test harness** for the system.

It helps you:

* Validate design correctness
* Simulate real-world scenarios
* Test edge cases (very important for interviews)

---

# 🎯 Design Philosophy in `main()`

---

## ❓ Why NOT use `new` (pointers)?

We use:

```cpp
vehicle v1("KA01", SMALL, false);
```

Instead of:

```cpp
vehicle* v1 = new vehicle(...);
```

---

### 💥 Reason:

> “Use stack allocation unless dynamic lifetime is required.”

---

## 🧠 Benefits:

* No memory leak risk
* Simpler code
* Automatic cleanup
* Clear ownership

---

## ⚔️ When WOULD we use pointers?

Only if:

* polymorphism needed
* object lifetime extends beyond scope
* shared ownership required

---

# 🚗 Example `main()` Implementation

---

```cpp
int main() {

    // Step 1: Create Strategy (Behavior)
    FirstFitStrategy strategy;

    // Step 2: Create Parking Lot
    ParkingLot lot(6, strategy);

    // Step 3: Create Vehicles
    vehicle v1("KA01", SMALL, false);
    vehicle v2("KA02", MEDIUM, false);
    vehicle v3("KA03", LARGE, true);   // EV
    vehicle v4("KA04", SMALL, true);   // EV
    vehicle v5("KA05", LARGE, false);

    cout << "\n--- Parking Vehicles ---\n";

    lot.parkveh(&v1);
    lot.parkveh(&v2);
    lot.parkveh(&v3);   // may fail (constraint)
    lot.parkveh(&v4);
    lot.parkveh(&v5);

    cout << "\n--- Duplicate Parking Test ---\n";
    lot.parkveh(&v1);   // should fail

    cout << "\n--- Unparking Vehicle ---\n";
    lot.unparkveh("KA02");

    cout << "\n--- Unparking Non-existing Vehicle ---\n";
    lot.unparkveh("KA99");

    cout << "\n--- Parking After Freeing Slot ---\n";
    vehicle v6("KA06", MEDIUM, false);
    lot.parkveh(&v6);

    cout << "\n--- EV Constraint Test ---\n";
    vehicle v7("KA07", LARGE, true);
    lot.parkveh(&v7);   // depends on availability

    return 0;
}
```

---

# 🔍 What This Tests

---

## ✅ 1. Normal Parking

* Vehicles get valid slots

---

## ❌ 2. Constraint Failure

* Large EV fails if no valid slot

---

## 🚫 3. Duplicate Detection

* Same vehicle cannot be parked twice

---

## 🔄 4. Slot Reuse

* After unpark, slot becomes available

---

## ❌ 5. Invalid Unpark

* Non-existing vehicle handled safely

---

## ⚡ 6. System Consistency

* `vehicleMap` and Slot always in sync

---

# 🧠 Key Learning from `main()`

---

## 🔹 1. Ownership Clarity

| Object   | Owner      |
| -------- | ---------- |
| Vehicle  | main()     |
| Slot     | ParkingLot |
| Strategy | main()     |

---

## 🔹 2. Pointer Usage

```cpp
lot.parkveh(&v1);
```

👉 Why pointer?

* Avoid copying object
* Pass reference to same object
* Slot stores pointer safely

---

## 🔹 3. System Flow Visibility

`main()` helps visualize:

```text
Vehicle → ParkingLot → Strategy → Slot
```

---

## 🔹 4. Edge Case Thinking

Always test:

* duplicates
* invalid operations
* constraint violations

---

# ⚔️ Interview Tip

Say this confidently:

> “I use a main test harness to validate edge cases like duplicate parking, constraint failures, and system consistency, ensuring both local and global correctness.”

---

# 🚀 Next Evolution

After `main()` validation, system can be extended with:

* 🏢 Multi-floor parking
* 🚪 Entry/Exit gates
* 🎟 Ticket system
* 💰 Pricing strategy

---

# 🎯 Final Takeaway

> `main()` is not just for running code —
> it is for **proving your design works under real scenarios**.

---
