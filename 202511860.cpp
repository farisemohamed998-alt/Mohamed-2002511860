#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

class User {
private:
    string name;
    string email;
    string phone;

public:
    User() : name(""), email(""), phone("") {}
    
    User(string n, string e, string p) : name(n), email(e), phone(p) {}
    
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    
    void setName(const string& n) { name = n; }
    void setEmail(const string& e) { email = e; }
    void setPhone(const string& p) { phone = p; }
    
    virtual void display() const {
        cout << "Name: " << name << ", Email: " << email << ", Phone: " << phone;
    }
    
    virtual ~User() {}
};

class VehicleOwner : public User {
private:
    string ownerID;
    
public:
    VehicleOwner() : User(), ownerID("") {}
    
    VehicleOwner(string n, string e, string p, string id) 
        : User(n, e, p), ownerID(id) {}
    
    string getOwnerID() const { return ownerID; }
    void setOwnerID(const string& id) { ownerID = id; }
    
    void display() const override {
        cout << "Owner ID: " << ownerID << ", ";
        User::display();
    }
    
    ~VehicleOwner() {}
};

class Vehicle {
private:
    string plateNumber;
    string vehicleType;
    int year;
    VehicleOwner owner;

public:
    Vehicle() : plateNumber(""), vehicleType(""), year(0), owner() {}
    
    Vehicle(string plate, string type, int y, VehicleOwner own) 
        : plateNumber(plate), vehicleType(type), year(y), owner(own) {}
    
    string getPlateNumber() const { return plateNumber; }
    string getVehicleType() const { return vehicleType; }
    int getYear() const { return year; }
    VehicleOwner getOwner() const { return owner; }
    
    void setPlateNumber(const string& plate) { plateNumber = plate; }
    void setVehicleType(const string& type) { vehicleType = type; }
    void setYear(int y) { year = y; }
    void setOwner(const VehicleOwner& own) { owner = own; }
    
    void display() const {
        cout << left << setw(12) << plateNumber
             << setw(15) << vehicleType
             << setw(8) << year
             << setw(20) << owner.getName()
             << setw(25) << owner.getEmail()
             << setw(15) << owner.getPhone() << endl;
    }
    
    string toCSV() const {
        stringstream ss;
        ss << plateNumber << ","
           << vehicleType << ","
           << year << ","
           << owner.getName() << ","
           << owner.getEmail() << ","
           << owner.getPhone();
        return ss.str();
    }
    
    static Vehicle fromCSV(const string& line) {
        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;
        
        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');
        
        plate = trim(plate);
        type = trim(type);
        name = trim(name);
        email = trim(email);
        phone = trim(phone);
        
        int year = stoi(yearStr);
        
        VehicleOwner owner(name, email, phone, "OWN_" + plate);
        return Vehicle(plate, type, year, owner);
    }
};

bool validateEmail(const string& email) {
    size_t atPos = email.find('@');
    size_t dotPos = email.rfind('.');
    
    if (atPos == string::npos || dotPos == string::npos || atPos > dotPos) {
        return false;
    }
    if (email.front() == '.' || email.front() == '@' || 
        email.back() == '.' || email.back() == '@') {
        return false;
    }
    return true;
}

bool validatePhone(const string& phone) {
    string p = trim(phone);
    if (p.length() != 13) return false;
    if (p.substr(0, 4) != "+250") return false;
    for (size_t i = 4; i < p.length(); i++) {
        if (!isdigit(p[i])) return false;
    }
    return true;
}

bool validatePlateNumber(const string& plate) {
    string p = trim(plate);
    if (p.length() < 5 || p.length() > 10) return false;
    
    bool hasLetters = false, hasDigits = false;
    for (char c : p) {
        if (isalpha(c)) hasLetters = true;
        if (isdigit(c)) hasDigits = true;
    }
    
    if (!hasLetters || !hasDigits) return false;
    if (!isalpha(p[0])) return false;
    
    return true;
}

bool validateYear(int year) {
    int currentYear = 2026;
    return (year >= 1900 && year <= currentYear);
}

bool validateVehicleType(const string& type) {
    string t = trim(type);
    if (t.empty()) return false;
    vector<string> validTypes = {"Sedan", "SUV", "Truck", "Motorcycle", "Bus", "Van", "Hatchback"};
    for (const string& vt : validTypes) {
        if (t == vt) return true;
    }
    return !t.empty();
}

void addVehicleRecord(const Vehicle& vehicle) {
    ofstream outFile("records.txt", ios::app);
    if (!outFile) {
        cout << "Error: Unable to open file for writing!" << endl;
        return;
    }
    outFile << vehicle.toCSV() << endl;
    outFile.close();
    cout << "Vehicle record added successfully!" << endl;
}

vector<Vehicle> loadAllVehicles() {
    vector<Vehicle> vehicles;
    ifstream inFile("records.txt");
    if (!inFile) {
        return vehicles;
    }
    
    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        try {
            Vehicle v = Vehicle::fromCSV(line);
            vehicles.push_back(v);
        } catch (const exception& e) {
            cout << "Warning: Skipping invalid line: " << line << endl;
        }
    }
    inFile.close();
    return vehicles;
}

void displayAllVehicles() {
    vector<Vehicle> vehicles = loadAllVehicles();
    
    if (vehicles.empty()) {
        cout << "\nNo records found in the system.\n" << endl;
        return;
    }
    
    cout << "\n" << string(95, '=') << endl;
    cout << left << setw(12) << "Plate Number"
         << setw(15) << "Vehicle Type"
         << setw(8) << "Year"
         << setw(20) << "Owner Name"
         << setw(25) << "Email"
         << setw(15) << "Phone" << endl;
    cout << string(95, '-') << endl;
    
    for (const auto& v : vehicles) {
        v.display();
    }
    cout << string(95, '=') << "\n" << endl;
}

void searchByPlateNumber(const string& plate) {
    vector<Vehicle> vehicles = loadAllVehicles();
    string searchPlate = trim(plate);
    
    for (const auto& v : vehicles) {
        if (v.getPlateNumber() == searchPlate) {
            cout << "\n========== VEHICLE FOUND ==========" << endl;
            cout << "Plate Number: " << v.getPlateNumber() << endl;
            cout << "Vehicle Type: " << v.getVehicleType() << endl;
            cout << "Year: " << v.getYear() << endl;
            cout << "Owner Name: " << v.getOwner().getName() << endl;
            cout << "Email: " << v.getOwner().getEmail() << endl;
            cout << "Phone: " << v.getOwner().getPhone() << endl;
            cout << "Owner ID: " << v.getOwner().getOwnerID() << endl;
            cout << "====================================\n" << endl;
            return;
        }
    }
    
    cout << "\nVehicle with plate number '" << searchPlate << "' does not exist in the system.\n" << endl;
}

void addNewVehicle() {
    string plateNumber, vehicleType, ownerName, email, phone;
    int year;
    
    cout << "\n========== ADD NEW VEHICLE RECORD ==========\n" << endl;
    
    cin.ignore();
    
    do {
        cout << "Enter Plate Number (e.g., RAA123A): ";
        getline(cin, plateNumber);
        if (!validatePlateNumber(plateNumber)) {
            cout << "Invalid plate number! Must contain letters and digits.\n";
        }
    } while (!validatePlateNumber(plateNumber));
    
    do {
        cout << "Enter Vehicle Type (Sedan, SUV, Truck, Motorcycle, Bus, Van, Hatchback): ";
        getline(cin, vehicleType);
        if (!validateVehicleType(vehicleType)) {
            cout << "Invalid vehicle type!\n";
        }
    } while (!validateVehicleType(vehicleType));
    
    do {
        cout << "Enter Year (1900-2026): ";
        cin >> year;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number.\n";
            year = 0;
        } else if (!validateYear(year)) {
            cout << "Invalid year! Must be between 1900 and 2026.\n";
        }
    } while (!validateYear(year));
    
    cin.ignore();
    
    do {
        cout << "Enter Owner Name: ";
        getline(cin, ownerName);
        if (ownerName.empty()) {
            cout << "Name cannot be empty!\n";
        }
    } while (ownerName.empty());
    
    do {
        cout << "Enter Email: ";
        getline(cin, email);
        if (!validateEmail(email)) {
            cout << "Invalid email! Must contain @ and .\n";
        }
    } while (!validateEmail(email));
    
    do {
        cout << "Enter Phone (+250XXXXXXXXX - exactly 13 characters): ";
        getline(cin, phone);
        if (!validatePhone(phone)) {
            cout << "Invalid phone! Must start with +250 and be exactly 13 characters.\n";
        }
    } while (!validatePhone(phone));
    
    VehicleOwner owner(ownerName, email, phone, "OWN_" + plateNumber);
    Vehicle newVehicle(plateNumber, vehicleType, year, owner);
    
    addVehicleRecord(newVehicle);
}

int main() {
    int choice;
    
    cout << "==============================================" << endl;
    cout << "  VEHICLE REGISTRATION & OWNER MANAGEMENT SYSTEM" << endl;
    cout << "==============================================" << endl;
    
    do {
        cout << "\n========== MAIN MENU ==========" << endl;
        cout << "1. Add New Vehicle Record" << endl;
        cout << "2. Display All Vehicles" << endl;
        cout << "3. Search Vehicle by Plate Number" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice (1-4): ";
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                addNewVehicle();
                break;
            case 2:
                displayAllVehicles();
                break;
            case 3: {
                string plate;
                cin.ignore();
                cout << "Enter Plate Number to search: ";
                getline(cin, plate);
                searchByPlateNumber(plate);
                break;
            }
            case 4:
                cout << "\nThank you for using the system. Goodbye!\n" << endl;
                break;
            default:
                cout << "Invalid choice! Please enter 1-4.\n";
        }
    } while (choice != 4);
    
    return 0;
}