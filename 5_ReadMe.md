# 🚗 Parking Lot System — Deep Dive (LLD + OOP)

This is not just a codebase.
This is a **mini simulation of a real-world system**, designed with OOP principles and interview-level thinking.

If you’re revisiting this in the future, this README will act like your **mental blueprint** 🧠

---

# 🧠 1. Problem We’re Solving

We want to build a system that can:

* Park vehicles
* Assign slots intelligently
* Generate tickets
* Calculate pricing on exit
* Prevent duplicate entries / exits

Sounds simple… until scale and design hit you.

---

# 💥 2. Naive Thinking (What would go wrong?)

Imagine writing this procedurally:

```cpp
if(slot[2] is free) park car
```

Problems:

* No abstraction
* No scalability (multi-floor? EV slots?)
* Hardcoded logic
* No ownership of data

👉 This is WHY OOP exists.

---

# 🧱 3. System Architecture (Big Picture)

```
ENTRY → ParkingLot → Floor → Strategy → Slot
EXIT  → Ticket → Pricing → Unpark
```

Think of it like:

* **EntryGate** = receptionist 🧑‍💼
* **ParkingLot** = brain 🧠
* **Floor** = building level 🏢
* **Strategy** = decision maker 🎯
* **Slot** = actual parking space 🚗

---

# 🧩 4. Core Components

---

## 🚪 EntryGate

### Responsibility:

* Accept vehicle
* Call parking system
* Generate ticket

### Key Idea:

> Doesn’t care HOW parking works

```cpp
Ticket* parkVehicle(vehicle &veh)
```

---

## 🧠 ParkingLot

### Responsibility:

* Orchestrates parking across floors
* Prevents duplicate vehicles
* Maintains global state

```cpp
unordered_map<string, Slot*> vehicleMap;
```

### Flow:

1. Check duplicate vehicle
2. Iterate floors
3. Ask floor for slot
4. Park vehicle
5. Store mapping

---

## 🏢 Floor

### Responsibility:

* Holds slots
* Delegates slot selection to strategy

```cpp
vector<Slot> slots;
FirstFitStrategy strat;
```

---

## 🎯 ParkingStrategy (Strategy Pattern)

### WHY?

Different parking behaviors possible:

* First Fit
* Nearest
* Priority-based

### Current Implementation:

```cpp
FirstFitStrategy
```

```cpp
Slot* findSlot(vector<Slot>& slots, vehicle* veh)
```

---

## 🚗 Slot

### Responsibility:

* Knows its own state
* Decides if it can accept vehicle

### Key Functions:

```cpp
bool canfit(vehicle* veh)
bool park(vehicle* veh)
void remove()
```

---

## 🎟 Ticket + TicketManager

### Responsibility:

* Generate unique tickets
* Track parking session

---

## 💰 Pricing Strategy

```cpp
HourlyPricing
```

👉 Decoupled → can plug different pricing logic

---

# 🔁 5. Full Flow

## ENTRY

```
main → EntryGate → ParkingLot → Floor → Strategy → Slot
```

1. Vehicle arrives
2. EntryGate calls `parkveh`
3. ParkingLot finds slot
4. Slot is assigned
5. Ticket generated

---

## EXIT

```
ExitGate → TicketManager → Pricing → ParkingLot
```

1. Ticket validated
2. Price calculated
3. Slot freed

---

# 🧠 6. Critical Design Decisions

---

## 🔥 1. Separation of Concerns

| Component  | Responsibility |
| ---------- | -------------- |
| Slot       | local state    |
| Floor      | grouping       |
| ParkingLot | orchestration  |
| Strategy   | decision       |

---

## 🔥 2. Strategy Pattern

Why?

> “What if parking logic changes?”

You don’t touch `Floor` or `ParkingLot`
You just plug a new strategy.

---

## 🔥 3. Encapsulation

Slot controls its own state:

```cpp
isoccupied
park()
remove()
```

👉 No external tampering

---

## 🔥 4. Abstraction

System hides complexity:

* EntryGate doesn’t know about slots
* Strategy doesn’t know about floors

---

# ⚠️ 7. The Bug You Faced (IMPORTANT LESSON)

## What you saw:

```
Car KA02 → Slot 2
Car KA03 → Slot 2
```

Looked like:

> ❌ Same slot reused

---

## Reality:

```
KA02 → Floor 1, Slot 2
KA03 → Floor 2, Slot 2
```

---

## Root Cause:

> ❝ Logging was incomplete ❞

You printed:

```
Slot 2
```

But actual identity is:

```
(Floor, Slot)
```

---

## 🧠 Lesson:

> ❝ Bad observability creates fake bugs ❞

---

# 🧠 8. Deep Insights (FAANG Level)

---

## 💎 1. Identity vs Representation

* `Slot*` → memory reference
* `(Floor, Slot)` → real-world identity

---

## 💎 2. Systems ≠ Code

Your logic was correct
But your **visibility was wrong**

---

## 💎 3. Abstractions must be consistent

Earlier mistake possibility:

* `canfit()` ignored occupancy
* multiple sources of truth

👉 Always keep **single source of truth**

---

## 💎 4. State Integrity

Avoid:

```cpp
vector<Slot> slots (copied)
```

Always ensure:

* no unintended copies
* consistent state

---

# 🚀 9. Future Improvements

---

## 🔧 1. Better Vehicle Mapping

Instead of:

```cpp
unordered_map<string, Slot*>
```

Use:

```cpp
struct ParkingInfo {
    int floorNumber;
    int slotNumber;
};
```

👉 More robust, serializable

---

## 🔧 2. Multiple Strategies

* VIP parking
* EV priority
* Nearest slot

---

## 🔧 3. Real-time tracking

* occupancy dashboard
* analytics

---

## 🔧 4. Multi-building support

* ParkingLot → multiple buildings

---

# ⚔️ 10. Interview Thinking Questions

---

### Q1:

Why not store only `Slot*`?

---

### Q2:

What breaks if we remove Strategy pattern?

---

### Q3:

Can Slot decide everything itself?

---

### Q4:

How would you support reservation?

---

### Q5:

What if pricing changes dynamically?

---

# 🧠 Final Thought

This system teaches one core truth:

> ❝ Good design is not about writing code
> It’s about controlling complexity ❞

---

If you understand this file deeply,
you’re not just writing OOP…

You’re **thinking like a system designer** 🚀
