#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <ctime>
#include <iomanip>
#include <cmath>
#include <limits>
#include <sstream>
#include <cctype>
#include <fstream>
#include <cstdlib>

using namespace std;

const string DATA_FILE = "parking_records.txt";

class ParkingSlot {
private:
    string slotID;
    string vehicleType;
    string zone;
    bool occupied;

public:
    ParkingSlot() {
        occupied = false;
    }

    ParkingSlot(string id, string type, string z) {
        slotID = id;
        vehicleType = type;
        zone = z;
        occupied = false;
    }

    string getSlotID() const { return slotID; }
    string getVehicleType() const { return vehicleType; }
    string getZone() const { return zone; }
    bool isOccupied() const { return occupied; }

    void setVehicleType(string type) { vehicleType = type; }
    void setZone(string z) { zone = z; }
    void setOccupied(bool value) { occupied = value; }
};

class Vehicle {
protected:
    string plateNumber;
    string vehicleType;

public:
    Vehicle() {}
    Vehicle(string p, string t) {
        plateNumber = p;
        vehicleType = t;
    }

    virtual ~Vehicle() {}

    string getPlateNumber() const { return plateNumber; }
    string getVehicleType() const { return vehicleType; }

    virtual string getInfo() const {
        return plateNumber + " (" + vehicleType + ")";
    }
};

class Car : public Vehicle {
public:
    Car(string p) : Vehicle(p, "Car") {}
};

class Truck : public Vehicle {
public:
    Truck(string p) : Vehicle(p, "Truck") {}
};

class Motorcycle : public Vehicle {
public:
    Motorcycle(string p) : Vehicle(p, "Motorcycle") {}
};

struct ParkingRecord {
    string plate;
    string type;
    string slotID;
    time_t entryTime;
};

struct Transaction {
    string plate;
    string type;
    string slotID;
    string zone;
    time_t entryTime;
    time_t exitTime;
    int hours;
    double rateUsed;
    double fee;
};

string trim(string value) {
    int start = 0;
    int end = (int)value.length() - 1;

    while (start <= end && isspace((unsigned char)value[start])) {
        start++;
    }

    while (end >= start && isspace((unsigned char)value[end])) {
        end--;
    }

    if (start > end) {
        return "";
    }

    return value.substr(start, end - start + 1);
}

string toUpperCase(string value) {
    for (int i = 0; i < (int)value.length(); i++) {
        value[i] = (char)toupper((unsigned char)value[i]);
    }
    return value;
}

string normalizeVehicleType(string value) {
    string upper = toUpperCase(trim(value));

    if (upper == "CAR") {
        return "Car";
    }
    if (upper == "TRUCK") {
        return "Truck";
    }
    if (upper == "MOTORCYCLE") {
        return "Motorcycle";
    }

    return "";
}

bool containsLetter(string value) {
    for (int i = 0; i < (int)value.length(); i++) {
        if (isalpha((unsigned char)value[i])) {
            return true;
        }
    }
    return false;
}

bool containsDigit(string value) {
    for (int i = 0; i < (int)value.length(); i++) {
        if (isdigit((unsigned char)value[i])) {
            return true;
        }
    }
    return false;
}

bool isValidSlotID(string value) {
    if (value.length() == 0 || value.length() > 15) {
        return false;
    }

    bool hasLetterOrDigit = false;
    for (int i = 0; i < (int)value.length(); i++) {
        char ch = value[i];
        if (isalnum((unsigned char)ch)) {
            hasLetterOrDigit = true;
        } else if (ch != '-') {
            return false;
        }
    }

    return hasLetterOrDigit;
}

bool isValidPlate(string value) {
    if (value.length() == 0 || value.length() > 15) {
        return false;
    }

    for (int i = 0; i < (int)value.length(); i++) {
        char ch = value[i];
        if (!isalnum((unsigned char)ch) && ch != '-') {
            return false;
        }
    }

    return containsLetter(value) && containsDigit(value);
}

bool isValidZoneName(string value) {
    if (value.length() == 0 || value.length() > 30) {
        return false;
    }

    for (int i = 0; i < (int)value.length(); i++) {
        char ch = value[i];
        if (!isalpha((unsigned char)ch) && ch != ' ' && ch != '-') {
            return false;
        }
    }

    return containsLetter(value);
}

string formatTime(time_t value) {
    tm* localTime = localtime(&value);
    if (localTime == NULL) {
        return "Invalid time";
    }

    char buffer[40];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime);
    return string(buffer);
}

vector<string> splitLine(string line, char delimiter) {
    vector<string> parts;
    string item;
    stringstream stream(line);

    while (getline(stream, item, delimiter)) {
        parts.push_back(item);
    }

    return parts;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

vector<string> splitLine(string line, char separator) {
    vector<string> parts;
    string item;
    stringstream ss(line);

    while (getline(ss, item, separator)) {
        parts.push_back(item);
    }

    return parts;
}

bool stringToDouble(string value, double& result) {
    stringstream ss(value);
    char extra;

    if (!(ss >> result)) {
        return false;
    }

    if (ss >> extra) {
        return false;
    }

    return true;
}

bool stringToInt(string value, int& result) {
    stringstream ss(value);
    char extra;

    if (!(ss >> result)) {
        return false;
    }

    if (ss >> extra) {
        return false;
    }

    return true;
}

bool stringToTime(string value, time_t& result) {
    double number;

    if (!stringToDouble(value, number)) {
        return false;
    }

    if (number < 0) {
        return false;
    }

    result = (time_t)number;
    return true;
}

string readLineValue(string prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return trim(value);
}

int readMenuChoice(string prompt, int minValue, int maxValue) {
    int choice;

    while (true) {
        cout << prompt;

        if (!(cin >> choice)) {
            clearInput();
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        clearInput();

        if (choice < minValue || choice > maxValue) {
            cout << "Choice must be between " << minValue << " and " << maxValue << ".\n";
            continue;
        }

        return choice;
    }
}

double readPositiveMoney(string prompt) {
    double value;

    while (true) {
        cout << prompt;

        if (!(cin >> value)) {
            clearInput();
            cout << "Invalid amount. Enter a positive number.\n";
            continue;
        }

        clearInput();

        if (value <= 0 || value > 10000000) {
            cout << "Amount must be greater than 0 and not above 10,000,000.\n";
            continue;
        }

        return value;
    }
}

int readNonNegativeMinutes(string prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (!(cin >> value)) {
            clearInput();
            cout << "Invalid number. Enter 0 or a positive number.\n";
            continue;
        }

        clearInput();

        if (value < 0) {
            cout << "Future dates are not allowed. Minutes already parked cannot be negative.\n";
            continue;
        }

        if (value > 525600) {
            cout << "Value too large. Enter minutes for one year or less.\n";
            continue;
        }

        return value;
    }
}

class ParkingManager {
private:
    vector<ParkingSlot> slots;
    map<string, ParkingRecord> parkedVehicles;
    vector<Transaction> history;
    map<string, double> rates;
    string slotsFile;
    string activeFile;
    string historyFile;
    string ratesFile;

    int findSlotByID(string id) {
        for (int i = 0; i < (int)slots.size(); i++) {
            if (slots[i].getSlotID() == id) {
                return i;
            }
        }
        return -1;
    }

    int findAvailableSlotIndex(string type) {
        for (int i = 0; i < (int)slots.size(); i++) {
            if (slots[i].getVehicleType() == type && !slots[i].isOccupied()) {
                return i;
            }
        }
        return -1;
    }

    Vehicle* createVehicle(string plate, string type) {
        if (type == "Car") {
            return new Car(plate);
        }
        if (type == "Truck") {
            return new Truck(plate);
        }
        return new Motorcycle(plate);
    }

    string getSlotZone(string slotID) {
        int index = findSlotByID(slotID);
        if (index == -1) {
            return "Unknown";
        }
        return slots[index].getZone();
    }

    bool saveSlots() {
        ofstream file(slotsFile.c_str());
        if (!file) {
            cout << "Warning: could not save parking slots file.\n";
            return false;
        }

        for (int i = 0; i < (int)slots.size(); i++) {
            file << slots[i].getSlotID() << "|"
                 << slots[i].getVehicleType() << "|"
                 << slots[i].getZone() << "|"
                 << (slots[i].isOccupied() ? 1 : 0) << "\n";
        }

        file.close();
        return true;
    }

    bool saveActiveParkings() {
        ofstream file(activeFile.c_str());
        if (!file) {
            cout << "Warning: could not save active parking file.\n";
            return false;
        }

        map<string, ParkingRecord>::iterator it;
        for (it = parkedVehicles.begin(); it != parkedVehicles.end(); ++it) {
            file << it->second.plate << "|"
                 << it->second.type << "|"
                 << it->second.slotID << "|"
                 << (long long)it->second.entryTime << "\n";
        }

        file.close();
        return true;
    }

    bool saveHistory() {
        ofstream file(historyFile.c_str());
        if (!file) {
            cout << "Warning: could not save transaction history file.\n";
            return false;
        }

        for (int i = 0; i < (int)history.size(); i++) {
            file << history[i].plate << "|"
                 << history[i].type << "|"
                 << history[i].slotID << "|"
                 << history[i].zone << "|"
                 << (long long)history[i].entryTime << "|"
                 << (long long)history[i].exitTime << "|"
                 << history[i].hours << "|"
                 << history[i].rateUsed << "|"
                 << history[i].fee << "\n";
        }

        file.close();
        return true;
    }

    bool saveRates() {
        ofstream file(ratesFile.c_str());
        if (!file) {
            cout << "Warning: could not save parking rates file.\n";
            return false;
        }

        file << "Motorcycle|" << rates["Motorcycle"] << "\n";
        file << "Car|" << rates["Car"] << "\n";
        file << "Truck|" << rates["Truck"] << "\n";

        file.close();
        return true;
    }

    void saveAllData() {
        saveSlots();
        saveActiveParkings();
        saveHistory();
        saveRates();
    }

    void loadSlots() {
        ifstream file(slotsFile.c_str());
        if (!file) {
            return;
        }

        string line;
        while (getline(file, line)) {
            vector<string> parts = splitLine(line, '|');
            if (parts.size() != 4) {
                continue;
            }

            string id = trim(parts[0]);
            string type = normalizeVehicleType(parts[1]);
            string zone = trim(parts[2]);
            bool occupied = parts[3] == "1";

            if (!isValidSlotID(id) || !isValidVehicleType(type) || !isValidZoneName(zone)) {
                continue;
            }

            if (findSlotByID(id) != -1) {
                continue;
            }

            ParkingSlot slot(id, type, zone);
            slot.setOccupied(occupied);
            slots.push_back(slot);
        }

        file.close();
    }

    void loadRates() {
        ifstream file(ratesFile.c_str());
        if (!file) {
            return;
        }

        string line;
        while (getline(file, line)) {
            vector<string> parts = splitLine(line, '|');
            if (parts.size() != 2) {
                continue;
            }

            string type = normalizeVehicleType(parts[0]);
            double rate = atof(parts[1].c_str());

            if (isValidVehicleType(type) && rate > 0 && rate <= 10000000) {
                rates[type] = rate;
            }
        }

        file.close();
    }

    void loadActiveParkings() {
        ifstream file(activeFile.c_str());
        if (!file) {
            return;
        }

        string line;
        while (getline(file, line)) {
            vector<string> parts = splitLine(line, '|');
            if (parts.size() != 4) {
                continue;
            }

            string plate = toUpperCase(trim(parts[0]));
            string type = normalizeVehicleType(parts[1]);
            string slotID = toUpperCase(trim(parts[2]));
            time_t entryTime = (time_t)atoll(parts[3].c_str());

            int slotIndex = findSlotByID(slotID);
            if (!isValidPlate(plate) || !isValidVehicleType(type) || slotIndex == -1) {
                continue;
            }

            if (slots[slotIndex].getVehicleType() != type || parkedVehicles.find(plate) != parkedVehicles.end()) {
                continue;
            }

            if (entryTime <= 0 || entryTime > time(NULL)) {
                continue;
            }

            ParkingRecord record;
            record.plate = plate;
            record.type = type;
            record.slotID = slotID;
            record.entryTime = entryTime;
            parkedVehicles[plate] = record;
            slots[slotIndex].setOccupied(true);
        }

        file.close();
    }

    void loadHistory() {
        ifstream file(historyFile.c_str());
        if (!file) {
            return;
        }

        string line;
        while (getline(file, line)) {
            vector<string> parts = splitLine(line, '|');
            if (parts.size() != 9) {
                continue;
            }

            Transaction t;
            t.plate = toUpperCase(trim(parts[0]));
            t.type = normalizeVehicleType(parts[1]);
            t.slotID = toUpperCase(trim(parts[2]));
            t.zone = trim(parts[3]);
            t.entryTime = (time_t)atoll(parts[4].c_str());
            t.exitTime = (time_t)atoll(parts[5].c_str());
            t.hours = atoi(parts[6].c_str());
            t.rateUsed = atof(parts[7].c_str());
            t.fee = atof(parts[8].c_str());

            if (!isValidPlate(t.plate) || !isValidVehicleType(t.type) || !isValidSlotID(t.slotID)) {
                continue;
            }
            if (!isValidZoneName(t.zone) || t.entryTime <= 0 || t.exitTime < t.entryTime) {
                continue;
            }
            if (t.hours <= 0 || t.rateUsed <= 0 || t.fee < 0) {
                continue;
            }

            history.push_back(t);
        }

        file.close();
    }

    void loadAllData() {
        loadSlots();
        loadRates();
        loadActiveParkings();
        loadHistory();
    }

public:
    ParkingManager() {
        slotsFile = "parking_slots.txt";
        activeFile = "active_parking.txt";
        historyFile = "parking_transactions.txt";
        ratesFile = "parking_rates.txt";

        rates["Motorcycle"] = 500;
        rates["Car"] = 1000;
        rates["Truck"] = 2000;

        loadAllData();
    }

    bool isValidVehicleType(string type) {
        return type == "Car" || type == "Truck" || type == "Motorcycle";
    }

    void showWelcome() {
        cout << "\n============================================================\n";
        cout << "        WELCOME TO KIGALI CITY SMART PARKING SYSTEM\n";
        cout << "============================================================\n";
        cout << "This system manages parking slots, vehicle entry, billing,\n";
        cout << "vehicle exit, payment records, history, and daily revenue.\n";
        cout << "Records are saved in text files, so active parking is kept\n";
        cout << "even after closing and reopening the program.\n";
        cout << "Default rates: Motorcycle 500, Car 1000, Truck 2000 RWF/hr.\n";
        cout << "Partial hours are billed as full hours.\n";
        cout << "============================================================\n";
    }

    void addSlot() {
        string id;
        string type;
        string zone;

        id = toUpperCase(readLineValue("Enter Slot ID: "));
        if (!isValidSlotID(id)) {
            cout << "Invalid Slot ID. Use letters, numbers, and hyphens only.\n";
            return;
        }

        if (findSlotByID(id) != -1) {
            cout << "Slot ID already exists. Duplicate slots are not allowed.\n";
            return;
        }

        type = normalizeVehicleType(readLineValue("Vehicle Type (Car/Truck/Motorcycle): "));
        if (!isValidVehicleType(type)) {
            cout << "Invalid vehicle type. Use Car, Truck, or Motorcycle.\n";
            return;
        }

        zone = readLineValue("Zone name: ");
        if (!isValidZoneName(zone)) {
            cout << "Invalid zone. Use letters, spaces, or hyphens only.\n";
            return;
        }

        slots.push_back(ParkingSlot(id, type, zone));
        saveSlots();
        cout << "Parking slot added successfully.\n";
    }

    void updateSlot() {
        string id = toUpperCase(readLineValue("Enter Slot ID to update: "));
        int index = findSlotByID(id);

        if (index == -1) {
            cout << "Slot not found.\n";
            return;
        }

        if (slots[index].isOccupied()) {
            cout << "Occupied slots cannot be updated. Exit the vehicle first.\n";
            return;
        }

        string type = normalizeVehicleType(readLineValue("New Vehicle Type (Car/Truck/Motorcycle): "));
        if (!isValidVehicleType(type)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        string zone = readLineValue("New Zone name: ");
        if (!isValidZoneName(zone)) {
            cout << "Invalid zone. Use letters, spaces, or hyphens only.\n";
            return;
        }

        slots[index].setVehicleType(type);
        slots[index].setZone(zone);
        saveSlots();
        cout << "Slot updated successfully.\n";
    }

    void deleteSlot() {
        string id = toUpperCase(readLineValue("Enter Slot ID to delete: "));
        int index = findSlotByID(id);

        if (index == -1) {
            cout << "Slot not found.\n";
            return;
        }

        if (slots[index].isOccupied()) {
            cout << "Occupied slots cannot be deleted. Exit the vehicle first.\n";
            return;
        }

        slots.erase(slots.begin() + index);
        saveSlots();
        cout << "Slot deleted successfully.\n";
    }

    void registerEntry() {
        string plate;
        string type;

        if (slots.empty()) {
            cout << "No slots configured. Please configure parking slots first.\n";
            return;
        }

        plate = toUpperCase(readLineValue("Plate Number: "));
        if (!isValidPlate(plate)) {
            cout << "Invalid plate. Use 1-15 letters/numbers/hyphens and include letters and numbers.\n";
            return;
        }

        if (parkedVehicles.find(plate) != parkedVehicles.end()) {
            cout << "Vehicle already parked. Duplicate active parking is not allowed.\n";
            return;
        }

        type = normalizeVehicleType(readLineValue("Vehicle Type (Car/Truck/Motorcycle): "));
        if (!isValidVehicleType(type)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        int index = findAvailableSlotIndex(type);
        if (index == -1) {
            cout << "No available slot for this vehicle type.\n";
            return;
        }

        int minutesAlreadyParked = readNonNegativeMinutes(
            "Minutes already parked for testing billing (0 for current time): "
        );

        Vehicle* vehicle = createVehicle(plate, type);

        slots[index].setOccupied(true);

        ParkingRecord record;
        record.plate = vehicle->getPlateNumber();
        record.type = vehicle->getVehicleType();
        record.slotID = slots[index].getSlotID();
        record.entryTime = time(NULL) - (minutesAlreadyParked * 60);

        parkedVehicles[plate] = record;
        saveSlots();
        saveActiveParkings();

        cout << "\nVehicle parked successfully.\n";
        cout << "Vehicle: " << vehicle->getInfo() << "\n";
        cout << "Allocated Slot: " << record.slotID << "\n";
        cout << "Zone: " << slots[index].getZone() << "\n";
        cout << "Entry Time: " << formatTime(record.entryTime) << "\n";

        delete vehicle;
    }

    void registerExit() {
        string plate = toUpperCase(readLineValue("Enter Plate Number: "));

        if (!isValidPlate(plate)) {
            cout << "Invalid plate format.\n";
            return;
        }

        if (parkedVehicles.find(plate) == parkedVehicles.end()) {
            cout << "Vehicle not found in active parking records.\n";
            return;
        }

        ParkingRecord record = parkedVehicles[plate];
        time_t exitTime = time(NULL);

        if (exitTime < record.entryTime) {
            cout << "System time error: exit time cannot be before entry time.\n";
            return;
        }

        double minutes = difftime(exitTime, record.entryTime) / 60.0;
        int hours = (int)ceil(minutes / 60.0);
        if (hours < 1) {
            hours = 1;
        }

        double rate = rates[record.type];
        double fee = hours * rate;

        int slotIndex = findSlotByID(record.slotID);
        if (slotIndex != -1) {
            slots[slotIndex].setOccupied(false);
        }

        Transaction t;
        t.plate = record.plate;
        t.type = record.type;
        t.slotID = record.slotID;
        t.zone = getSlotZone(record.slotID);
        t.entryTime = record.entryTime;
        t.exitTime = exitTime;
        t.hours = hours;
        t.rateUsed = rate;
        t.fee = fee;

        history.push_back(t);
        parkedVehicles.erase(plate);
        saveSlots();
        saveActiveParkings();
        saveHistory();

        cout << "\n================ PARKING RECEIPT ================\n";
        cout << "Plate       : " << record.plate << "\n";
        cout << "Type        : " << record.type << "\n";
        cout << "Slot        : " << record.slotID << "\n";
        cout << "Zone        : " << t.zone << "\n";
        cout << "Entry Time  : " << formatTime(record.entryTime) << "\n";
        cout << "Exit Time   : " << formatTime(exitTime) << "\n";
        cout << "Hours Billed: " << hours << "\n";
        cout << "Rate Used   : " << fixed << setprecision(0) << rate << " RWF/hr\n";
        cout << "Total Fee   : " << fixed << setprecision(0) << fee << " RWF\n";
        cout << "=================================================\n";
    }

    void updateRates() {
        string type = normalizeVehicleType(readLineValue("Vehicle Type (Car/Truck/Motorcycle): "));

        if (!isValidVehicleType(type)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        double rate = readPositiveMoney("New hourly rate in RWF: ");
        rates[type] = rate;
        saveRates();
        cout << "Rate updated successfully. Completed transactions are not changed.\n";
    }

    void showAllSlots() {
        cout << "\nALL CONFIGURED PARKING SLOTS\n";

        if (slots.empty()) {
            cout << "No slots configured.\n";
            return;
        }

        cout << left << setw(12) << "Slot ID"
             << setw(15) << "Type"
             << setw(20) << "Zone"
             << setw(12) << "Status" << "\n";
        cout << "----------------------------------------------------------\n";

        for (int i = 0; i < (int)slots.size(); i++) {
            cout << left << setw(12) << slots[i].getSlotID()
                 << setw(15) << slots[i].getVehicleType()
                 << setw(20) << slots[i].getZone()
                 << setw(12) << (slots[i].isOccupied() ? "Occupied" : "Available")
                 << "\n";
        }
    }

    void showAvailableSlots() {
        cout << "\nAVAILABLE SLOTS\n";
        bool found = false;

        for (int i = 0; i < (int)slots.size(); i++) {
            if (!slots[i].isOccupied()) {
                found = true;
                cout << slots[i].getSlotID()
                     << " | " << slots[i].getVehicleType()
                     << " | " << slots[i].getZone() << "\n";
            }
        }

        if (!found) {
            cout << "No available slots.\n";
        }
    }

    void showParkedVehicles() {
        cout << "\nCURRENTLY PARKED VEHICLES\n";

        if (parkedVehicles.empty()) {
            cout << "No vehicles parked.\n";
            return;
        }

        map<string, ParkingRecord>::iterator it;
        for (it = parkedVehicles.begin(); it != parkedVehicles.end(); ++it) {
            cout << it->second.plate
                 << " | " << it->second.type
                 << " | Slot: " << it->second.slotID
                 << " | Entry: " << formatTime(it->second.entryTime) << "\n";
        }
    }

    void showVehicleHistory() {
        string plate = toUpperCase(readLineValue("Enter Plate Number: "));

        if (!isValidPlate(plate)) {
            cout << "Invalid plate format.\n";
            return;
        }

        bool found = false;
        cout << "\nVEHICLE HISTORY FOR " << plate << "\n";

        for (int i = 0; i < (int)history.size(); i++) {
            if (history[i].plate == plate) {
                found = true;
                cout << history[i].plate
                     << " | " << history[i].type
                     << " | Slot " << history[i].slotID
                     << " | " << history[i].hours << " hr(s)"
                     << " | " << fixed << setprecision(0) << history[i].fee << " RWF"
                     << " | Exit: " << formatTime(history[i].exitTime) << "\n";
            }
        }

        if (!found) {
            cout << "No completed history found for this vehicle.\n";
        }
    }

    void showHistory() {
        cout << "\nTRANSACTION HISTORY\n";

        if (history.empty()) {
            cout << "No transactions available.\n";
            return;
        }

        for (int i = 0; i < (int)history.size(); i++) {
            cout << history[i].plate
                 << " | " << history[i].type
                 << " | Slot " << history[i].slotID
                 << " | " << history[i].hours << " hr(s)"
                 << " | Rate " << fixed << setprecision(0) << history[i].rateUsed
                 << " | Fee " << fixed << setprecision(0) << history[i].fee << " RWF\n";
        }
    }

    void showRevenue() {
        double total = 0;
        double motorcycleTotal = 0;
        double carTotal = 0;
        double truckTotal = 0;

        for (int i = 0; i < (int)history.size(); i++) {
            total += history[i].fee;

            if (history[i].type == "Motorcycle") {
                motorcycleTotal += history[i].fee;
            } else if (history[i].type == "Car") {
                carTotal += history[i].fee;
            } else if (history[i].type == "Truck") {
                truckTotal += history[i].fee;
            }
        }

        cout << "\nDAILY REVENUE REPORT\n";
        cout << "Completed Transactions: " << history.size() << "\n";
        cout << "Motorcycle Revenue    : " << fixed << setprecision(0) << motorcycleTotal << " RWF\n";
        cout << "Car Revenue           : " << fixed << setprecision(0) << carTotal << " RWF\n";
        cout << "Truck Revenue         : " << fixed << setprecision(0) << truckTotal << " RWF\n";
        cout << "Total Revenue         : " << fixed << setprecision(0) << total << " RWF\n";
    }

    void showRates() {
        cout << "\nCURRENT RATES\n";
        cout << "Motorcycle: " << fixed << setprecision(0) << rates["Motorcycle"] << " RWF/hr\n";
        cout << "Car       : " << fixed << setprecision(0) << rates["Car"] << " RWF/hr\n";
        cout << "Truck     : " << fixed << setprecision(0) << rates["Truck"] << " RWF/hr\n";
    }

    void loadDemoSlots() {
        if (slots.size() > 0) {
            cout << "Demo slots can only be loaded when no slots exist.\n";
            return;
        }

        slots.push_back(ParkingSlot("M-01", "Motorcycle", "North Zone"));
        slots.push_back(ParkingSlot("M-02", "Motorcycle", "North Zone"));
        slots.push_back(ParkingSlot("C-01", "Car", "Central Zone"));
        slots.push_back(ParkingSlot("C-02", "Car", "Central Zone"));
        slots.push_back(ParkingSlot("T-01", "Truck", "Logistics Zone"));

        saveSlots();
        cout << "Demo slots loaded successfully.\n";
    }
};

void showMenu() {
    cout << "\n================ MAIN MENU ================\n";
    cout << "1. Configure Parking Slot\n";
    cout << "2. Update Parking Slot\n";
    cout << "3. Delete Parking Slot\n";
    cout << "4. Register Vehicle Entry\n";
    cout << "5. Register Vehicle Exit and Payment\n";
    cout << "6. Update Parking Prices\n";
    cout << "7. View All Parking Slots\n";
    cout << "8. View Available Slots\n";
    cout << "9. View Parked Vehicles\n";
    cout << "10. View Vehicle History\n";
    cout << "11. View Transaction History\n";
    cout << "12. View Daily Revenue\n";
    cout << "13. View Current Rates\n";
    cout << "14. Load Demo Slots\n";
    cout << "15. Exit\n";
    cout << "===========================================\n";
}

int main() {
    ParkingManager manager;
    int choice;

    manager.showWelcome();

    do {
        showMenu();
        choice = readMenuChoice("Enter Choice: ", 1, 15);

        try {
            switch (choice) {
                case 1:
                    manager.addSlot();
                    break;
                case 2:
                    manager.updateSlot();
                    break;
                case 3:
                    manager.deleteSlot();
                    break;
                case 4:
                    manager.registerEntry();
                    break;
                case 5:
                    manager.registerExit();
                    break;
                case 6:
                    manager.updateRates();
                    break;
                case 7:
                    manager.showAllSlots();
                    break;
                case 8:
                    manager.showAvailableSlots();
                    break;
                case 9:
                    manager.showParkedVehicles();
                    break;
                case 10:
                    manager.showVehicleHistory();
                    break;
                case 11:
                    manager.showHistory();
                    break;
                case 12:
                    manager.showRevenue();
                    break;
                case 13:
                    manager.showRates();
                    break;
                case 14:
                    manager.loadDemoSlots();
                    break;
                case 15:
                    cout << "Thank you for using Kigali City Smart Parking System.\n";
                    break;
            }
        } catch (...) {
            cout << "Unexpected error occurred. Program recovered safely.\n";
        }

    } while (choice != 15);

    return 0;
}
