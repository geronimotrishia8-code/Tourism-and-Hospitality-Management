#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

const int ROOMS = 10;
const int DAYS = 7;
const int MAX_BOOKINGS = 50;
const double VAT_RATE = 0.12;
const double LONG_STAY_DISCOUNT = 0.10;


int roomNo[ROOMS];
string roomType[ROOMS];
double roomRate[ROOMS];


int bkRoom[MAX_BOOKINGS];
string bkGuest[MAX_BOOKINGS];
int bkStart[MAX_BOOKINGS];
int bkNights[MAX_BOOKINGS];
double bkBill[MAX_BOOKINGS];
bool bkActive[MAX_BOOKINGS];
int bookingCount = 0;


int calendar[ROOMS][DAYS];

const string DAY_NAMES[DAYS] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};


void initRooms() {
    for (int i = 0; i < ROOMS; i++) {
        if (i < 5)      { roomNo[i] = 101 + i; roomType[i] = "Standard"; roomRate[i] = 1500.00; }
        else if (i < 8) { roomNo[i] = 201 + (i - 5); roomType[i] = "Deluxe"; roomRate[i] = 2500.00; }
        else            { roomNo[i] = 301 + (i - 8); roomType[i] = "Suite"; roomRate[i] = 4500.00; }
        for (int d = 0; d < DAYS; d++) calendar[i][d] = -1;
    }
}

int readInt(const string &prompt, int minV, int maxV) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minV && value <= maxV) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input. Enter a number from " << minV << " to " << maxV << ".\n";
    }
}

string toLower(string s) {
    for (size_t i = 0; i < s.length(); i++) s[i] = tolower(s[i]);
    return s;
}

int findRoom(int number) {
    for (int i = 0; i < ROOMS; i++)
        if (roomNo[i] == number) return i;
    return -1;
}

bool isFree(int room, int start, int nights) {
    for (int d = start - 1; d < start - 1 + nights; d++)
        if (calendar[room][d] != -1) return false;
    return true;
}

void markDays(int room, int start, int nights, int id) {
    for (int d = start - 1; d < start - 1 + nights; d++)
        calendar[room][d] = id;
}

double computeBill(int room, int nights) {
    double base = roomRate[room] * nights;
    double discount = (nights >= 5) ? base * LONG_STAY_DISCOUNT : 0.0;
    double taxed = (base - discount) * (1 + VAT_RATE);
    return taxed;
}

void showRooms() {
    cout << "\nROOM AVAILABILITY (X = booked, . = free)\n";
    cout << "Room  Type      Rate/Night  ";
    for (int d = 0; d < DAYS; d++) cout << DAY_NAMES[d] << " ";
    cout << "\n--------------------------------------------------------------\n";
    for (int i = 0; i < ROOMS; i++) {
        cout << left << setw(6) << roomNo[i] << setw(10) << roomType[i]
             << setw(12) << fixed << setprecision(2) << roomRate[i];
        for (int d = 0; d < DAYS; d++)
            cout << (calendar[i][d] == -1 ? " .  " : " X  ");
        cout << "\n";
    }
}

void printBooking(int id) {
    int r = bkRoom[id];
    cout << left << setw(5) << id + 1 << setw(18) << bkGuest[id]
         << setw(7) << roomNo[r] << setw(10) << roomType[r]
         << setw(6) << DAY_NAMES[bkStart[id] - 1] << setw(8) << bkNights[id]
         << right << setw(12) << fixed << setprecision(2) << bkBill[id] << "\n";
}

void printHeader() {
    cout << left << setw(5) << "ID" << setw(18) << "Guest" << setw(7) << "Room"
         << setw(10) << "Type" << setw(6) << "Day" << setw(8) << "Nights"
         << right << setw(12) << "Total (PHP)" << "\n";
    cout << "-------------------------------------------------------------------\n";
}


void addBooking() {
    if (bookingCount >= MAX_BOOKINGS) {
        cout << "Booking list is full.\n";
        return;
    }
    showRooms();
    int number = readInt("\nEnter room number to book: ", 101, 399);
    int room = findRoom(number);
    if (room == -1) { cout << "Room does not exist.\n"; return; }

    string name;
    cout << "Guest name: ";
    getline(cin, name);
    if (name.empty()) { cout << "Name cannot be empty.\n"; return; }

    int start = readInt("Check-in day (1=Mon ... 7=Sun): ", 1, 7);
    int nights = readInt("Number of nights: ", 1, DAYS - start + 1);

    if (!isFree(room, start, nights)) {
        cout << "Room is not available on those days.\n";
        return;
    }

    int id = bookingCount;
    bkRoom[id] = room;
    bkGuest[id] = name;
    bkStart[id] = start;
    bkNights[id] = nights;
    bkBill[id] = computeBill(room, nights);
    bkActive[id] = true;
    markDays(room, start, nights, id);
    bookingCount++;

    cout << "\nBooking saved! Booking ID: " << id + 1 << "\n";
    if (nights >= 5) cout << "10% long-stay discount applied.\n";
    cout << "Total bill (incl. 12% VAT): PHP " << fixed << setprecision(2) << bkBill[id] << "\n";
}

void viewBookings() {
    bool any = false;
    cout << "\n";
    for (int i = 0; i < bookingCount; i++) {
        if (!bkActive[i]) continue;
        if (!any) { printHeader(); any = true; }
        printBooking(i);
    }
    if (!any) cout << "No bookings yet.\n";
    showRooms();
}

void searchBooking() {
    cout << "Search by: 1. Guest name  2. Room number\n";
    int opt = readInt("Choice: ", 1, 2);
    bool found = false;

    if (opt == 1) {
        string key;
        cout << "Enter name (or part of it): ";
        getline(cin, key);
        key = toLower(key);
        for (int i = 0; i < bookingCount; i++) {
            if (bkActive[i] && toLower(bkGuest[i]).find(key) != string::npos) {
                if (!found) { cout << "\n"; printHeader(); found = true; }
                printBooking(i);
            }
        }
    } else {
        int number = readInt("Enter room number: ", 101, 399);
        for (int i = 0; i < bookingCount; i++) {
            if (bkActive[i] && roomNo[bkRoom[i]] == number) {
                if (!found) { cout << "\n"; printHeader(); found = true; }
                printBooking(i);
            }
        }
    }
    if (!found) cout << "No matching booking found.\n";
}

void updateBooking() {
    if (bookingCount == 0) { cout << "No bookings to update.\n"; return; }
    int id = readInt("Enter booking ID to update: ", 1, MAX_BOOKINGS) - 1;
    if (id >= bookingCount || !bkActive[id]) { cout << "Booking not found.\n"; return; }

    int room = bkRoom[id];
    int oldStart = bkStart[id], oldNights = bkNights[id];
    cout << "Current: " << bkGuest[id] << ", Room " << roomNo[room]
         << ", " << DAY_NAMES[oldStart - 1] << ", " << oldNights << " night(s)\n";

    int start = readInt("New check-in day (1-7): ", 1, 7);
    int nights = readInt("New number of nights: ", 1, DAYS - start + 1);

    markDays(room, oldStart, oldNights, -1);
    if (!isFree(room, start, nights)) {
        markDays(room, oldStart, oldNights, id);
        cout << "Room is not available on the new dates. No changes made.\n";
        return;
    }
    markDays(room, start, nights, id);
    bkStart[id] = start;
    bkNights[id] = nights;
    bkBill[id] = computeBill(room, nights);
    cout << "Booking updated. New total: PHP " << fixed << setprecision(2) << bkBill[id] << "\n";
}

void deleteBooking() {
    if (bookingCount == 0) { cout << "No bookings to delete.\n"; return; }
    int id = readInt("Enter booking ID to cancel: ", 1, MAX_BOOKINGS) - 1;
    if (id >= bookingCount || !bkActive[id]) { cout << "Booking not found.\n"; return; }

    markDays(bkRoom[id], bkStart[id], bkNights[id], -1);
    bkActive[id] = false;
    cout << "Booking #" << id + 1 << " (" << bkGuest[id] << ") cancelled.\n";
}

void displaySummary() {
    int active = 0, totalNights = 0, occupiedCells = 0;
    double revenue = 0;
    int perDay[DAYS] = {0};

    for (int i = 0; i < bookingCount; i++) {
        if (!bkActive[i]) continue;
        active++;
        totalNights += bkNights[i];
        revenue += bkBill[i];
    }
    for (int r = 0; r < ROOMS; r++)
        for (int d = 0; d < DAYS; d++)
            if (calendar[r][d] != -1) { occupiedCells++; perDay[d]++; }

    double occupancy = 100.0 * occupiedCells / (ROOMS * DAYS);

    cout << "\n=========== SUMMARY ===========\n";
    cout << "Active bookings   : " << active << "\n";
    cout << "Total room-nights : " << totalNights << "\n";
    cout << "Total revenue     : PHP " << fixed << setprecision(2) << revenue << "\n";
    if (active > 0)
        cout << "Average per booking: PHP " << revenue / active << "\n";
    cout << "Weekly occupancy  : " << setprecision(1) << occupancy << "%\n\n";
    cout << "Rooms occupied per day:\n";
    for (int d = 0; d < DAYS; d++)
        cout << "  " << DAY_NAMES[d] << ": " << perDay[d] << "/" << ROOMS << "\n";
}


int main() {
    initRooms();
    int choice;
    do {
        cout << "\n==================================\n";
        cout << "   HOTEL RESERVATION SYSTEM\n";
        cout << "==================================\n";
        cout << "1. Add Booking\n";
        cout << "2. View Bookings\n";
        cout << "3. Search Booking\n";
        cout << "4. Update Booking\n";
        cout << "5. Cancel Booking\n";
        cout << "6. Display Summary\n";
        cout << "7. Exit\n";
        cout << "==================================\n";
        choice = readInt("Enter your choice: ", 1, 7);

        switch (choice) {
            case 1: addBooking(); break;
            case 2: viewBookings(); break;
            case 3: searchBooking(); break;
            case 4: updateBooking(); break;
            case 5: deleteBooking(); break;
            case 6: displaySummary(); break;
            case 7: cout << "Thank you for using the system. Goodbye!\n"; break;
        }
    } while (choice != 7);

    return 0;
}
