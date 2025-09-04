// BusReservationSystem.cpp
// Console-based Bus Reservation System in C++
// Features:
//  - View bus schedules (list)
//  - Book tickets (by bus number, quantity, seat numbers, passenger names)
//  - Cancel reservations (by bus number, seat numbers)
//  - Status board (seat availability + passenger names)
//  - Admin login to add buses
// Implementation uses: arrays, loops, if-else, and functions like cancel() and login().

#include <iostream>
#include <iomanip>
#include <string>
#include <limits> 

using namespace std;

// -------------------------------
// Configuration constants
// -------------------------------
const int MAX_BUSES  = 10;   // maximum buses system will hold
const int MAX_SEATS  = 40;   // seats per bus (1..40)
const int MAX_TRIES  = 3;    // login attempts

// -------------------------------
// Data model for a Bus
// -------------------------------
struct Bus {
    string number;                    // unique bus number (e.g., "1201A")
    string driver;                    // driver's name
    string fromCity;                  // origin
    string toCity;                    // destination
    string departTime;                // e.g., "08:30"
    string arrivalTime;               // e.g., "14:45"
    string seats[MAX_SEATS + 1];      // seat[1..MAX_SEATS]; store passenger name or "Empty"
    bool   active = false;            // slot used flag
};

// -------------------------------
// Global storage (arrays)
// -------------------------------
Bus buses[MAX_BUSES];     // fixed array of buses
int busCount = 0;         // number of active buses

// -------------------------------
// Utility helpers (simple, array-based)
// -------------------------------

// Initialize all seats of a bus to "Empty"
void emptySeats(Bus &b) {
    for (int i = 1; i <= MAX_SEATS; ++i) {
        b.seats[i] = "Empty";
    }
}

// Find bus index by its number (string). Return -1 if not found.
int findBusIndexByNumber(const string &busNo) {
    for (int i = 0; i < MAX_BUSES; ++i) {
        if (buses[i].active && buses[i].number == busNo) return i;
    }
    return -1;
}

// Print a header line for nicer tables
void printHeader(const string &title) {
    cout << "\n========== " << title << " ==========\n";
}

// Display a single bus row in the schedules list
void printBusRow(const Bus &b, int idxDisplay) {
    cout << left << setw(6) << idxDisplay
         << setw(12) << b.number
         << setw(16) << b.driver
         << setw(14) << b.fromCity
         << setw(14) << b.toCity
         << setw(10) << b.departTime
         << setw(10) << b.arrivalTime
         << "\n";
}

// Count available seats on a bus
int countAvailableSeats(const Bus &b) {
    int freeCount = 0;
    for (int i = 1; i <= MAX_SEATS; ++i) {
        if (b.seats[i] == "Empty") ++freeCount;
    }
    return freeCount;
}

// Show a seat map (4 seats per row) with names or "Empty"
void showSeatMap(const Bus &b) {
    cout << "\nSeat Map (1-" << MAX_SEATS << "):\n";
    for (int i = 1; i <= MAX_SEATS; ++i) {
        cout << setw(2) << i << ":" << (b.seats[i] == "Empty" ? "--" : b.seats[i]);
        if (i % 4 == 0) cout << "\n"; else cout << "   ";
    }
}

// -------------------------------
// Core features
// -------------------------------

// Admin: create/add a new bus schedule
void createBus() {
    if (busCount >= MAX_BUSES) {
        printHeader("Create Bus");
        cout << "Cannot add more buses (capacity full: " << MAX_BUSES << ").\n";
        return;
    }

    // Find a free slot
    int slot = -1;
    for (int i = 0; i < MAX_BUSES; ++i) {
        if (!buses[i].active) { slot = i; break; }
    }
    if (slot == -1) {
        // Should not happen because of busCount check, but safe-guard anyway
        printHeader("Create Bus");
        cout << "No free slot found.\n";
        return;
    }

    printHeader("Create Bus");
    Bus &b = buses[slot];

    // Input bus number (unique key)
    cout << "Enter bus number (unique): ";
    string busNo;
    cin >> busNo;

    if (findBusIndexByNumber(busNo) != -1) {
        cout << "Bus number already exists. Creation cancelled.\n";
        return;
    }

    b.number = busNo;

    cout << "Enter driver name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline
    getline(cin, b.driver);

    cout << "From city: ";
    getline(cin, b.fromCity);

    cout << "To city: ";
    getline(cin, b.toCity);

    cout << "Departure time (HH:MM): ";
    cin >> b.departTime;

    cout << "Arrival time   (HH:MM): ";
    cin >> b.arrivalTime;

    emptySeats(b);
    b.active = true;
    ++busCount;

    cout << "Bus " << b.number << " added successfully.\n";
}

// List all active bus schedules
void showBusList() {
    printHeader("Bus Schedules");
    if (busCount == 0) {
        cout << "No buses available. (Ask admin to add schedules.)\n";
        return;
    }

    cout << left << setw(6) << "No."
         << setw(12) << "BusNo"
         << setw(16) << "Driver"
         << setw(14) << "From"
         << setw(14) << "To"
         << setw(10) << "Depart"
         << setw(10) << "Arrive" << "\n";

    int row = 1;
    for (int i = 0; i < MAX_BUSES; ++i) {
        if (buses[i].active) {
            printBusRow(buses[i], row++);
        }
    }
}

// Show detailed status board for a specific bus
void statusBoard() {
    printHeader("Bus Status Board");
    cout << "Enter bus number: ";
    string busNo; cin >> busNo;

    int idx = findBusIndexByNumber(busNo);
    if (idx == -1) {
        cout << "Bus not found.\n";
        return;
    }

    Bus &b = buses[idx];
    cout << "Bus " << b.number << " | " << b.fromCity << " -> " << b.toCity
         << " | " << b.departTime << " - " << b.arrivalTime << "\n";
    cout << "Available seats: " << countAvailableSeats(b) << "/" << MAX_SEATS << "\n";
    showSeatMap(b);
}

// Book tickets on a bus by selecting seat numbers and entering names
void reserve() {
    printHeader("Ticket Reservation");
    if (busCount == 0) {
        cout << "No buses to reserve. Please check schedules later.\n";
        return;
    }

    cout << "Enter bus number: ";
    string busNo; cin >> busNo;

    int idx = findBusIndexByNumber(busNo);
    if (idx == -1) {
        cout << "Bus not found.\n";
        return;
    }

    Bus &b = buses[idx];
    int freeSeats = countAvailableSeats(b);
    if (freeSeats == 0) {
        cout << "Sorry, no seats available on this bus.\n";
        return;
    }

    cout << "How many tickets do you want to book? ";
    int qty; cin >> qty;

    if (qty <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }
    if (qty > freeSeats) {
        cout << "Only " << freeSeats << " seats are available.\n";
        return;
    }

    // Show current seat map before booking
    showSeatMap(b);

    // Loop to collect seat numbers and passenger names
    for (int i = 1; i <= qty; ++i) {
        int seatNo;
        cout << "\nSelect seat number " << i << " of " << qty << " (1-" << MAX_SEATS << "): ";
        cin >> seatNo;

        if (seatNo < 1 || seatNo > MAX_SEATS) {
            cout << "Invalid seat number. Try again.\n";
            --i; // repeat this iteration
            continue;
        }
        if (b.seats[seatNo] != "Empty") {
            cout << "Seat already booked by [" << b.seats[seatNo] << "]. Choose another.\n";
            --i; // repeat
            continue;
        }

        cout << "Enter passenger name for seat " << seatNo << ": ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover newline
        string name; getline(cin, name);
        if (name.empty()) {
            cout << "Name cannot be empty. Try again.\n";
            --i; continue;
        }

        b.seats[seatNo] = name;
        cout << "Booked seat " << seatNo << " for " << name << ".\n";
    }

    cout << "\nBooking complete. Updated seat map:\n";
    showSeatMap(b);
}

// Cancel reservations by bus number and seat numbers
void cancel() {
    printHeader("Cancel Reservation");
    if (busCount == 0) {
        cout << "No buses in the system.\n";
        return;
    }

    cout << "Enter bus number: ";
    string busNo; cin >> busNo;

    int idx = findBusIndexByNumber(busNo);
    if (idx == -1) {
        cout << "Bus not found.\n";
        return;
    }

    Bus &b = buses[idx];
    cout << "How many seats do you want to cancel? ";
    int qty; cin >> qty;

    if (qty <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }

    for (int i = 1; i <= qty; ++i) {
        int seatNo;
        cout << "Enter seat number to cancel (" << i << " of " << qty << "): ";
        cin >> seatNo;

        if (seatNo < 1 || seatNo > MAX_SEATS) {
            cout << "Invalid seat number. Skipping.\n";
            continue;
        }
        if (b.seats[seatNo] == "Empty") {
            cout << "Seat " << seatNo << " is already empty.\n";
        } else {
            cout << "Cancelled seat " << seatNo << " (was booked by " << b.seats[seatNo] << ").\n";
            b.seats[seatNo] = "Empty";
        }
    }

    cout << "\nUpdated seat map:\n";
    showSeatMap(b);
}

// -------------------------------
// Login + Admin menu
// -------------------------------

// Very simple admin authentication (for demo)
// Username: admin  Password: 1234
bool login() {
    printHeader("Admin Login");
    const string USER = "admin";
    const string PASS = "1234";

    for (int attempt = 1; attempt <= MAX_TRIES; ++attempt) {
        string u, p;
        cout << "Username: "; cin >> u;
        cout << "Password: "; cin >> p;
        if (u == USER && p == PASS) {
            cout << "Login successful.\n";
            return true;
        } else {
            cout << "Invalid credentials (" << attempt << "/" << MAX_TRIES << ").\n";
        }
    }
    cout << "Too many attempts. Returning to main menu.\n";
    return false;
}

// Admin menu loop
void adminMenu() {
    if (!login()) return;

    while (true) {
        printHeader("Admin Menu");
        cout << "1. Add/Create Bus\n";
        cout << "2. View Bus Schedules\n";
        cout << "0. Back to Main Menu\n";
        cout << "Select: ";
        int ch; cin >> ch;

        if (ch == 1) {
            createBus();
        } else if (ch == 2) {
            showBusList();
        } else if (ch == 0) {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

// -------------------------------
// Main menu
// -------------------------------
int main() {
    // (Optional) Seed with one demo bus so the UI isn't empty on first run
    buses[0].number = "1201A";
    buses[0].driver = "A. Kumar";
    buses[0].fromCity = "Delhi";
    buses[0].toCity = "Jaipur";
    buses[0].departTime = "08:30";
    buses[0].arrivalTime = "13:15";
    emptySeats(buses[0]);
    buses[0].active = true;
    busCount = 1;

    while (true) {
        printHeader("Bus Reservation System");
        cout << "1. Admin Login\n";
        cout << "2. Check Bus Schedules\n";
        cout << "3. Book Tickets\n";
        cout << "4. Cancel Reservation\n";
        cout << "5. Bus Status Board\n";
        cout << "0. Exit\n";
        cout << "Select: ";

        int choice; 
        if (!(cin >> choice)) {
            // Handle non-integer input
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number.\n";
            continue;
        }

        if (choice == 1) {
            adminMenu();
        } else if (choice == 2) {
            showBusList();
        } else if (choice == 3) {
            reserve();
        } else if (choice == 4) {
            cancel();
        } else if (choice == 5) {
            statusBoard();
        } else if (choice == 0) {
            printHeader("Goodbye");
            cout << "Exiting system.\n";
            break;
        } else {
            cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}
