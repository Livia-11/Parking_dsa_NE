# Kigali City Smart Parking Management System

This is a console-based Smart Parking Management System for Kigali City public parking areas. It uses in-memory data structures only, so all records reset when the program exits.

## How to Compile and Run

Using `g++`:

```bash
g++ main.cpp -o parking
./parking
```

On Windows PowerShell with MinGW:

```powershell
g++ main.cpp -o parking.exe
.\parking.exe
```

## Default Hourly Parking Rates

- Motorcycle: 500 RWF/hour
- Car: 1,000 RWF/hour
- Truck: 2,000 RWF/hour

Partial hours are charged as full hours. For example, 15 minutes is billed as 1 hour, and 1 hour 20 minutes is billed as 2 hours.

Rates can be updated while the program is running. Completed parking transactions keep the exact rate and total fee used at the time of exit, so later price updates do not change historical records.

## Menu Options

1. Configure Parking Slot
2. Update Parking Slot
3. Delete Parking Slot
4. Register Vehicle Entry
5. Register Vehicle Exit and Payment
6. Update Parking Prices
7. View All Parking Slots
8. View Available Slots
9. View Parked Vehicles
10. View Vehicle History
11. View Transaction History
12. View Daily Revenue
13. View Current Rates
14. Load Demo Slots
15. Exit

## Suggested Test Flow

1. Choose option `14` to load demo slots.
2. Choose option `7` to view configured slots.
3. Choose option `4`, enter plate `RAC-123A`, choose `Car`, and enter `15` minutes already parked.
4. Choose option `9` to confirm the vehicle is parked.
5. Choose option `5`, enter `RAC-123A`, and confirm the bill is 1 charged hour.
6. Choose option `6`, update the car rate to a new value.
7. Choose option `10` for `RAC-123A` and confirm the completed transaction kept its original rate.
8. Choose option `12` to view daily revenue.

## Data Structures and DSA Justification

- `vector<ParkingSlot>` stores parking slots and supports insertion, update, deletion, and traversal for reports.
- `map<string, ParkingRecord>` stores active parked vehicles by plate number, preventing duplicate active parking and supporting efficient lookup.
- `vector<Transaction>` stores completed parking history and supports traversal for vehicle history and daily revenue reports.
- `map<string, double>` stores active hourly rates by vehicle type, allowing controlled price updates while preserving old rates inside completed transactions.
- Traversal is used in reports, insertion is used for new slots/transactions, deletion is used when removing slots and exiting vehicles, and update is used for slot status and parking rates.

## OOP Design

- Encapsulation is used through the `ParkingManagementSystem` class, which owns slots, active parking records, rates, and history.
- Abstraction and polymorphism are shown through the abstract `Vehicle` class with derived `Motorcycle`, `Car`, and `Truck` classes.
- Validation functions isolate input rules for identifiers, plate numbers, names, numeric ranges, and vehicle types.

## Validation and Safeguards

- Prevents duplicate slot IDs.
- Prevents a vehicle from being parked more than once at the same time.
- Handles unavailable slot situations gracefully.
- Blocks deleting or reconfiguring occupied slots.
- Rejects invalid, empty, negative, out-of-range, and malformed inputs.
- Avoids unsafe raw memory management by using `unique_ptr`.
- Preserves completed transaction prices after future rate updates.
