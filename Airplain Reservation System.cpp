#include <iostream>
using namespace std;

/* =========================
   CONFIGURATION CONSTANTS
   ========================= */
const int ROWS = 12;
const int COLS = 7;

// Class row ranges
const int FC_START = 0;
const int FC_END   = 1;

const int BC_START = 2;
const int BC_END   = 3;

const int EC_START = 4;
const int EC_END   = 11;

// Fare structure
const int FARE_FIRST    = 18000;
const int FARE_BUSINESS = 14000;
const int FARE_ECONOMY  = 10000;

/* =========================
   UTILITY FUNCTIONS
   ========================= */

int countAvailableSeats(int seats[ROWS][COLS], int startRow, int endRow) {
    int count = 0;

    for (int r = startRow; r <= endRow; r++) {
        for (int c = 0; c < COLS; c++) {
            if (seats[r][c] == 0) count++;
        }
    }
    return count;
}

bool allocateSeats(int seats[ROWS][COLS], int startRow, int endRow, int requiredSeats) {
    int booked = 0;

    for (int r = startRow; r <= endRow && booked < requiredSeats; r++) {
        for (int c = 0; c < COLS && booked < requiredSeats; c++) {
            if (seats[r][c] == 0) {
                seats[r][c] = 1;
                booked++;
            }
        }
    }
    return booked == requiredSeats;
}

/* =========================
   BOOKING FUNCTIONS
   ========================= */

bool bookSeats(
    int seats[ROWS][COLS],
    int startRow,
    int endRow,
    int requiredSeats,
    const string& className,
    int farePerSeat
) {
    if (requiredSeats <= 0) {
        cout << "Invalid input: seats must be greater than 0.\n";
        return false;
    }

    int available = countAvailableSeats(seats, startRow, endRow);

    if (requiredSeats > available) {
        cout << "Not enough " << className << " seats. Only "
             << available << " available.\n";
        return false;
    }

    allocateSeats(seats, startRow, endRow, requiredSeats);

    cout << "Successfully booked " << requiredSeats << " "
         << className << " seat(s).\n";
    cout << "Total Fare: Rs. " << requiredSeats * farePerSeat << "\n";

    return true;
}

/* =========================
   DISPLAY FUNCTIONS
   ========================= */

void showFare() {
    cout << "\n----- Fare Information -----\n";
    cout << "First Class    : Rs. " << FARE_FIRST << "\n";
    cout << "Business Class : Rs. " << FARE_BUSINESS << "\n";
    cout << "Economy Class  : Rs. " << FARE_ECONOMY << "\n";
    cout << "----------------------------\n";
}

void showSeatingPlan(int seats[ROWS][COLS]) {
    cout << "\n=========== Seating Plan ===========\n";
    cout << "(O = Available, X = Reserved)\n\n";
    cout << "      1  2  3  4  5  6  7\n";
    cout << "     ----------------------\n";

    for (int r = 0; r < ROWS; r++) {

        if (r == FC_START) cout << "[First Class]\n";
        else if (r == BC_START) cout << "[Business Class]\n";
        else if (r == EC_START) cout << "[Economy Class]\n";

        cout << "Row " << r + 1 << " : ";

        for (int c = 0; c < COLS; c++) {
            cout << (seats[r][c] == 0 ? "O " : "X ");
        }
        cout << "\n";
    }

    cout << "\nAvailable Seats:\n";
    cout << "First Class    : " << countAvailableSeats(seats, FC_START, FC_END) << "\n";
    cout << "Business Class : " << countAvailableSeats(seats, BC_START, BC_END) << "\n";
    cout << "Economy Class  : " << countAvailableSeats(seats, EC_START, EC_END) << "\n";
}

void resetSystem(int seats[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            seats[r][c] = 0;
        }
    }
    cout << "System reset successful. All seats are now available.\n";
}

/* =========================
   MENU
   ========================= */

void showMenu() {
    cout << "\n==============================\n";