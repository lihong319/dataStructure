/****************************************************
 * ONE FILE - UNIFIED MENU (Array + Singly + Doubly)
 * - NO changes inside your existing functions
 * - Only wrapped each system in a namespace
 * - Removed duplicate mains by renaming them
 * - One global main() that lets you choose the system
 ****************************************************/

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "Psapi.lib")
#endif

using namespace std;

/* =========================================================================================
   MODULE 1: ARRAY SYSTEM  (Your code unchanged; only wrapped + entry function added)
   ========================================================================================= */
namespace ArraySystem {

    using namespace std;
    using namespace std::chrono;

    // ================= CONSTANTS =================
    const int MAX_PASSENGERS = 10020;
    const int MAX_PLANES = 100;
    const int ROWS = 30;
    const int COLS = 6;
    const int SEATS_PER_PLANE = ROWS * COLS;

    // ================= STRUCTURES =================
    struct Passenger {
        int id;
        string name;
        int row;
        char col;
        int cls;   // 1=Economy, 2=Business, 3=First
    };

    struct Airplane {
        int seat[ROWS][COLS]; // 2D seat array (row/col)
    };

    // ================= GLOBAL STORAGE =================
    Passenger passengers[MAX_PASSENGERS];
    int passengerCount = 0;

    Airplane planes[MAX_PLANES];
    int airplaneCount = 0;

    Passenger waitlist[MAX_PASSENGERS];
    int waitlistCount = 0;

    int occupiedSeats[MAX_PLANES];
    int fullAirplaneCount = 0;

    // ================= HELPER FUNCTIONS =================
    bool isValidSeat(int row, char col) {
        return row >= 1 && row <= ROWS && col >= 'A' && col <= 'F';
    }

    string classToString(int cls) {
        switch (cls) {
        case 1: return "Economy";
        case 2: return "Business";
        case 3: return "First";
        default: return "Unknown";
        }
    }

    void printPerformance(high_resolution_clock::time_point start,
        high_resolution_clock::time_point end,
        const string& op) {
        auto duration = duration_cast<microseconds>(end - start);
        cout << "[TIME] " << op << " took "
            << fixed << setprecision(3)
            << duration.count() / 1000.0 << " ms\n";
    }

    void printArrayMemoryUsage() {
        cout << "[MEMORY] Array memory usage: "
            << sizeof(Passenger) * MAX_PASSENGERS
            << " bytes\n";
    }

    // ================= COMPARISON FUNCTIONS FOR SORTING =================
    bool comparePassengerByID(const Passenger& a, const Passenger& b) {
        return a.id < b.id;
    }

    bool comparePassengerByRow(const Passenger& a, const Passenger& b) {
        if (a.row != b.row) return a.row < b.row;
        return a.col < b.col;
    }

    // ================= INSERTION SORT FUNCTIONS =================
    void insertionSortByID(Passenger arr[], int count) {
        for (int i = 1; i < count; i++) {
            Passenger key = arr[i];
            int j = i - 1;

            while (j >= 0 && arr[j].id > key.id) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    void insertionSortByRow(Passenger arr[], int count) {
        for (int i = 1; i < count; i++) {
            Passenger key = arr[i];
            int j = i - 1;

            while (j >= 0 && (arr[j].row > key.row ||
                (arr[j].row == key.row && arr[j].col > key.col))) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    // ================= BINARY SEARCH FUNCTION =================
    int binarySearchPassenger(int id) {
        int left = 0;
        int right = passengerCount - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (passengers[mid].id == id) return mid;
            else if (passengers[mid].id < id) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }

    // ================= WAITLIST SEARCH FUNCTION =================
    int findInWaitlist(int row, char col) {
        for (int i = 0; i < waitlistCount; i++) {
            if (waitlist[i].row == row && waitlist[i].col == col) return i;
        }
        return -1;
    }

    // ================= INPUT VALIDATION =================
    void inputValidRow(int& row) {
        do {
            cout << "Enter Seat Row (1-30): ";
            cin >> row;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid row. Try again.\n";
                row = 0;
            }
            else if (row < 1 || row > ROWS) {
                cout << "[ERROR] Invalid row. Try again.\n";
            }
        } while (row < 1 || row > ROWS);
    }

    char inputValidColumn() {
        char col;
        do {
            cout << "Enter Seat Column (A-F): ";
            cin >> col;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid column. Try again.\n";
                col = ' ';
            }
            else {
                col = toupper((unsigned char)col);
                if (col < 'A' || col > 'F')
                    cout << "[ERROR] Invalid column. Try again.\n";
            }
        } while (col < 'A' || col > 'F');
        return col;
    }

    int inputValidClass() {
        int cls;
        do {
            cout << "\nChoose Class:\n";
            cout << "1. Economy\n";
            cout << "2. Business\n";
            cout << "3. First\n";
            cout << "Enter choice: ";
            cin >> cls;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid choice. Please try again.\n";
                cls = 0;
            }
            else if (cls < 1 || cls > 3) {
                cout << "[ERROR] Invalid choice. Please try again.\n";
            }
        } while (cls < 1 || cls > 3);
        return cls;
    }

    // ================= PLANE FUNCTIONS =================
    void initPlanes() {
        airplaneCount = 0;
        fullAirplaneCount = 0;
        for (int p = 0; p < MAX_PLANES; p++) {
            occupiedSeats[p] = 0;
            for (int r = 0; r < ROWS; r++) {
                for (int c = 0; c < COLS; c++) {
                    planes[p].seat[r][c] = -1;
                }
            }
        }
    }

    int assignSingleSeat(const Passenger& p) {
        int colIndex = p.col - 'A';

        for (int plane = 0; plane < MAX_PLANES; plane++) {
            if (planes[plane].seat[p.row - 1][colIndex] == -1) {
                planes[plane].seat[p.row - 1][colIndex] = p.id;

                occupiedSeats[plane]++;
                if (occupiedSeats[plane] == SEATS_PER_PLANE) {
                    fullAirplaneCount++;
                }

                if (plane >= airplaneCount)
                    airplaneCount = plane + 1;

                return plane;
            }
        }
        return -1;
    }

    void freeSeat(int passengerID, int& freedRow, char& freedCol) {
        for (int p = 0; p < airplaneCount; p++) {
            for (int r = 0; r < ROWS; r++) {
                for (int c = 0; c < COLS; c++) {
                    if (planes[p].seat[r][c] == passengerID) {
                        if (occupiedSeats[p] == SEATS_PER_PLANE) {
                            fullAirplaneCount--;
                        }

                        planes[p].seat[r][c] = -1;
                        occupiedSeats[p]--;

                        freedRow = r + 1;
                        freedCol = 'A' + c;
                        return;
                    }
                }
            }
        }
    }

    // ================= LOAD DATA =================
    void loadData() {
        auto start = high_resolution_clock::now(); 
        ifstream file("flight_passenger_data.csv");
        if (!file) {
            cout << "[ERROR] Cannot open dataset file.\n";
            return;
        }

        string line;
        getline(file, line);

        while (getline(file, line)) {
            stringstream ss(line);
            string temp;

            Passenger p;

            if (!getline(ss, temp, ',')) continue;
            p.id = stoi(temp);

            if (!getline(ss, p.name, ',')) continue;

            if (!getline(ss, temp, ',')) continue;
            p.row = stoi(temp);

            if (!getline(ss, temp, ',')) continue;
            p.col = toupper((unsigned char)temp[0]);

            if (!getline(ss, temp, ',')) continue;

            temp.erase(temp.find_last_not_of(" \n\r\t") + 1);
            temp.erase(0, temp.find_first_not_of(" \n\r\t"));

            if (temp == "Economy") p.cls = 1;
            else if (temp == "Business") p.cls = 2;
            else if (temp == "First") p.cls = 3;
            else continue;

            if (!isValidSeat(p.row, p.col)) continue;

            if (assignSingleSeat(p) == -1) {
                if (waitlistCount < MAX_PASSENGERS) {
                    waitlist[waitlistCount++] = p;
                }
            }
            else {
                passengers[passengerCount++] = p;
            }
        }

        file.close();

        insertionSortByID(passengers, passengerCount);
        insertionSortByID(waitlist, waitlistCount);
        auto end = high_resolution_clock::now();

        cout << "[OK] Dataset loaded: " << passengerCount << " passengers\n";
        cout << "[OK] Waitlist: " << waitlistCount << " passengers\n";
        printPerformance(start, end, "Load Data from CSV");
        printArrayMemoryUsage();
    }

    // ================= MENU FUNCTIONS =================
    void seatReportArray() {
        int planeInput;
        do {
            cout << "Choose Airplane (1 - " << airplaneCount << "): ";
            cin >> planeInput;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid input. Please enter a number only.\n";
                planeInput = -1;
            }
            else if (planeInput < 1 || planeInput > airplaneCount) {
                cout << "[ERROR] Invalid airplane index.\n";
            }
        } while (planeInput < 1 || planeInput > airplaneCount);

        int plane = planeInput - 1;

        auto start = high_resolution_clock::now();

        int sortOption;
        do {
            cout << "\nSort by:\n";
            cout << "1. Seat Number (Row then Column)\n";
            cout << "2. Passenger ID\n";
            cout << "Enter choice: ";
            cin >> sortOption;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid choice. Please enter a number only.\n";
                sortOption = -1;
            }
            else if (sortOption < 1 || sortOption > 2) {
                cout << "[ERROR] Invalid option.\n";
            }
        } while (sortOption < 1 || sortOption > 2);

        if (sortOption == 1) {
            cout << "\n=== Airplane " << planeInput << " Seating Chart ===\n";
            cout << "    A      B      C      D      E      F\n";
            for (int r = 1; r <= ROWS; r++) {
                if (r < 10) cout << " ";
                cout << r << " ";
                for (char c = 'A'; c <= 'F'; c++) {
                    int colIndex = c - 'A';
                    if (planes[plane].seat[r - 1][colIndex] == -1)
                        cout << "  --   ";
                    else
                        cout << setw(5) << planes[plane].seat[r - 1][colIndex] << "  ";
                }
                cout << endl;
            }
        }
        else {
            Passenger temp[SEATS_PER_PLANE];
            int count = 0;

            for (int r = 0; r < ROWS; r++) {
                for (int c = 0; c < COLS; c++) {
                    if (planes[plane].seat[r][c] != -1) {
                        int idx = binarySearchPassenger(planes[plane].seat[r][c]);
                        if (idx != -1) temp[count++] = passengers[idx];
                    }
                }
            }

            insertionSortByID(temp, count);

            cout << "\n=== Airplane " << planeInput << " Passengers (sorted by ID) ===\n";
            cout << "ID    | Row | Col | Class\n";
            cout << "------|-----|-----|----------\n";
            for (int i = 0; i < count; i++) {
                cout << setw(5) << temp[i].id << " | "
                    << setw(3) << temp[i].row << " | "
                    << setw(3) << temp[i].col << " | "
                    << classToString(temp[i].cls) << endl;
            }
            cout << "\nTotal passengers: " << count << "/" << SEATS_PER_PLANE << endl;
        }

        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        cout << "[TIME] Seat Report took "
            << fixed << setprecision(3)
            << duration.count() / 1000.0 << " ms\n";
        printArrayMemoryUsage();
    }

    void reservationArray() {
        if (passengerCount >= MAX_PASSENGERS) {
            cout << "[ERROR] Passenger list full.\n";
            return;
        }

        Passenger p;
        do {
            cout << "Enter Passenger ID: ";
            cin >> p.id;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid ID. Please enter a number only.\n";
                p.id = -1;
            }
            else if (p.id <= 0) {
                cout << "[ERROR] ID must be a positive number.\n";
            }
        } while (p.id <= 0);

        if (binarySearchPassenger(p.id) != -1) {
            cout << "[ERROR] Duplicate ID.\n";
            return;
        }

        cin.ignore(10000, '\n');
        cout << "Enter Name: ";
        getline(cin, p.name);

        inputValidRow(p.row);
        p.col = inputValidColumn();

        if (p.row >= 1 && p.row <= 3) {
            p.cls = 3;
            cout << "[INFO] Auto-assigned to First Class\n";
        }
        else if (p.row >= 4 && p.row <= 10) {
            p.cls = 2;
            cout << "[INFO] Auto-assigned to Business Class\n";
        }
        else {
            p.cls = 1;
            cout << "[INFO] Auto-assigned to Economy Class\n";
        }

        auto start = high_resolution_clock::now();

        int planeNum = assignSingleSeat(p);

        if (planeNum == -1) {
            waitlist[waitlistCount++] = p;
            auto end = high_resolution_clock::now();
            cout << "[INFO] All airplanes full for seat " << p.row << p.col
                << ". Added to waitlist (Position: " << waitlistCount << ")\n";
            printPerformance(start, end, "Array Reservation (Waitlist)");
            printArrayMemoryUsage();
            return;
        }

        passengers[passengerCount++] = p;
        insertionSortByID(passengers, passengerCount);

        auto end = high_resolution_clock::now();
        cout << "[OK] Reservation successful on Airplane " << (planeNum + 1) << ".\n";
        printPerformance(start, end, "Array Reservation");
        printArrayMemoryUsage();
    }

    void cancellationArray() {
        int id;
        do {
            cout << "Enter PassengerID to cancel: ";
            cin >> id;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid ID. Please enter a number only.\n";
                id = -1;
            }
            else if (id <= 0) {
                cout << "[ERROR] ID must be a positive number.\n";
            }
        } while (id <= 0);

        auto start = high_resolution_clock::now();

        int index = binarySearchPassenger(id);

        if (index != -1) {
            int freedRow;
            char freedCol;

            freeSeat(id, freedRow, freedCol);

            int waitlistIdx = findInWaitlist(freedRow, freedCol);

            if (waitlistIdx != -1) {
                Passenger waitlistPassenger = waitlist[waitlistIdx];
                int planeNum = assignSingleSeat(waitlistPassenger);

                if (planeNum != -1) {
                    passengers[index] = waitlistPassenger;
                    insertionSortByID(passengers, passengerCount);

                    for (int j = waitlistIdx; j < waitlistCount - 1; j++)
                        waitlist[j] = waitlist[j + 1];
                    waitlistCount--;

                    auto end = high_resolution_clock::now();
                    cout << "[OK] Reservation cancelled.\n";
                    cout << "[INFO] Seat " << freedRow << freedCol
                        << " reassigned from waitlist to " << waitlistPassenger.name
                        << " (ID: " << waitlistPassenger.id << ")\n";
                    printPerformance(start, end, "Array Cancellation with Waitlist Assignment");
                    printArrayMemoryUsage();
                    return;
                }
            }

            for (int j = index; j < passengerCount - 1; j++)
                passengers[j] = passengers[j + 1];
            passengerCount--;

            auto end = high_resolution_clock::now();
            cout << "[OK] Reservation cancelled.\n";
            printPerformance(start, end, "Array Cancellation");
            printArrayMemoryUsage();
            return;
        }

        auto end = high_resolution_clock::now();
        cout << "[INFO] Passenger not found.\n";
        printPerformance(start, end, "Array Cancellation");
        printArrayMemoryUsage();
    }

    void seatLookupArray() {
        int id;
        do {
            cout << "Enter PassengerID to search: ";
            cin >> id;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid ID. Please enter a number only.\n";
                id = -1;
            }
            else if (id <= 0) {
                cout << "[ERROR] ID must be a positive number.\n";
            }
        } while (id <= 0);

        auto start = high_resolution_clock::now();

        int index = binarySearchPassenger(id);
        bool found = (index != -1);
        Passenger result;
        int planeNum = -1;

        if (found) {
            result = passengers[index];

            for (int p = 0; p < airplaneCount; p++) {
                int colIndex = result.col - 'A';
                if (planes[p].seat[result.row - 1][colIndex] == id) {
                    planeNum = p + 1;
                    break;
                }
            }
        }

        auto end = high_resolution_clock::now();

        if (found) {
            cout << "\n========== PASSENGER DETAILS ==========\n";
            cout << "ID: " << result.id << "\n";
            cout << "Name: " << result.name << "\n";
            cout << "Seat: " << result.row << result.col << "\n";
            cout << "Class: " << classToString(result.cls) << "\n";
            cout << "Airplane: " << planeNum << "\n";
            cout << "=======================================\n";
        }
        else {
            cout << "[INFO] Passenger not found.\n";
        }

        auto duration = duration_cast<microseconds>(end - start);
        cout << "[TIME] Seat Lookup took "
            << fixed << setprecision(3)
            << duration.count() / 1000.0 << " ms\n";
        printArrayMemoryUsage();
    }

    void passengerManifestArray() {
        int option;
        do {
            cout << "\nPassenger Manifest Options:\n";
            cout << "1. List by Class (all planes)\n";
            cout << "2. List by Airplane (specific plane)\n";
            cout << "Enter choice: ";
            cin >> option;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid choice. Please enter a number only.\n";
                option = -1;
            }
            else if (option < 1 || option > 2) {
                cout << "[ERROR] Invalid option.\n";
            }
        } while (option < 1 || option > 2);

        auto start = high_resolution_clock::now();

        if (option == 1) {
            int cls = inputValidClass();

            int count = 0;
            cout << "\nPassengers in " << classToString(cls) << " class (all planes):\n";
            cout << "ID    | Name                      | Seat  | Airplane\n";
            cout << "------|---------------------------|-------|----------\n";

            for (int i = 0; i < passengerCount; i++) {
                if (passengers[i].cls == cls) {
                    int planeNum = -1;
                    for (int p = 0; p < airplaneCount; p++) {
                        int colIndex = passengers[i].col - 'A';
                        if (planes[p].seat[passengers[i].row - 1][colIndex] == passengers[i].id) {
                            planeNum = p + 1;
                            break;
                        }
                    }

                    cout << setw(5) << passengers[i].id << " | "
                        << setw(25) << left << passengers[i].name << right << " | "
                        << setw(2) << passengers[i].row << passengers[i].col << "   | "
                        << setw(8) << planeNum << endl;
                    count++;
                }
            }

            cout << "\nTotal: " << count << " passengers in "
                << classToString(cls) << " class\n";
        }
        else {
            int planeInput;
            do {
                cout << "Choose Airplane (1 - " << airplaneCount << "): ";
                cin >> planeInput;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[ERROR] Invalid input. Please enter a number only.\n";
                    planeInput = -1;
                }
                else if (planeInput < 1 || planeInput > airplaneCount) {
                    cout << "[ERROR] Invalid airplane index.\n";
                }
            } while (planeInput < 1 || planeInput > airplaneCount);

            int plane = planeInput - 1;

            Passenger temp[SEATS_PER_PLANE];
            int count = 0;

            for (int r = 0; r < ROWS; r++) {
                for (int c = 0; c < COLS; c++) {
                    if (planes[plane].seat[r][c] != -1) {
                        int idx = binarySearchPassenger(planes[plane].seat[r][c]);
                        if (idx != -1) temp[count++] = passengers[idx];
                    }
                }
            }

            insertionSortByRow(temp, count);

            cout << "\n=== Passenger Manifest - Airplane " << planeInput << " ===\n";
            cout << "ID    | Name                      | Seat  | Class\n";
            cout << "------|---------------------------|-------|----------\n";

            for (int i = 0; i < count; i++) {
                cout << setw(5) << temp[i].id << " | "
                    << setw(25) << left << temp[i].name << right << " | "
                    << setw(2) << temp[i].row << temp[i].col << "   | "
                    << classToString(temp[i].cls) << endl;
            }

            cout << "\nTotal: " << count << " passengers\n";
            cout << "Occupied: " << count << "/" << SEATS_PER_PLANE
                << " seats (" << fixed << setprecision(1)
                << (count * 100.0 / SEATS_PER_PLANE) << "%)\n";
        }

        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        cout << "[TIME] Passenger Manifest took "
            << fixed << setprecision(3)
            << duration.count() / 1000.0 << " ms\n";
        printArrayMemoryUsage();
    }

    void viewWaitlistArray() {
        auto start = high_resolution_clock::now();

        if (waitlistCount == 0) {
            cout << "[INFO] Waitlist is empty.\n";
        }
        else {
            cout << "\n========== WAITLIST ==========\n";
            cout << "Position | ID    | Name                      | Seat  | Class\n";
            cout << "---------|-------|---------------------------|-------|----------\n";

            for (int i = 0; i < waitlistCount; i++) {
                cout << setw(8) << (i + 1) << " | "
                    << setw(5) << waitlist[i].id << " | "
                    << setw(25) << left << waitlist[i].name << right << " | "
                    << setw(2) << waitlist[i].row << waitlist[i].col << "   | "
                    << classToString(waitlist[i].cls) << endl;
            }
            cout << "==============================\n";
            cout << "Total in waitlist: " << waitlistCount << "\n";
        }

        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        cout << "[TIME] View Waitlist took "
            << fixed << setprecision(3)
            << duration.count() / 1000.0 << " ms\n";
        printArrayMemoryUsage();
    }

    void menuArray() {
        int choice;
        do {
            cout << "\n========== Array-Based Seat Management ==========\n";
            cout << "1. Seat Reservation\n";
            cout << "2. Seat Cancellation\n";
            cout << "3. Seat Lookup (Search by ID)\n";
            cout << "4. Passenger Manifest (Filter/List)\n";
            cout << "5. Seat Report (View Seating Chart)\n";
            cout << "6. View Waitlist\n";
            cout << "0. Back to Main Menu\n";
            cout << "==================================================\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid choice. Please enter a number only.\n";
                choice = -1;
                continue;
            }

            switch (choice) {
            case 1: reservationArray(); break;
            case 2: cancellationArray(); break;
            case 3: seatLookupArray(); break;
            case 4: passengerManifestArray(); break;
            case 5: seatReportArray(); break;
            case 6: viewWaitlistArray(); break;
            case 0: cout << "Returning to main menu...\n"; break;
            default: cout << "[ERROR] Invalid choice.\n";
            }
        } while (choice != 0);
    }

    // ===== Entry for Array system (so we don't use your old menuMain) =====
    int run() {
        cout << "========================================================\n";
        cout << "  FLIGHT RESERVATION & SEATING MANAGEMENT SYSTEM (Array)\n";
        cout << "========================================================\n\n";

        initPlanes();
        loadData();

        cout << "\n========== System Status ==========\n";
        cout << "Seat assignment completed.\n";
        cout << "Total airplanes used: " << airplaneCount << "\n";
        cout << "Fully occupied airplanes: " << fullAirplaneCount << "\n";
        cout << "===================================\n";

        // Go directly to ARRAY menu (no extra storage-type menu)
        menuArray();
        return 0;
    }

} // namespace ArraySystem


/* =========================================================================================
   MODULE 2: SINGLY LINKED LIST SYSTEM (Your code unchanged; wrapped + entry function)
   ========================================================================================= */
namespace SinglySystem {

    using namespace std;

    const int MAX_PASSENGERS = 10000;
    const int MAX_AIRPLANE = 70;
    const int ROWS = 30;
    const int COLS = 6;

    struct passengerListSingly {
        int PassengerID;
        string name;
        int SeatRow;
        char SeatColumn;
        string airplaneClass;

        passengerListSingly* next;
    };

    struct airplaneLinkedListSingly {
        int airplaneID;
        int PassengerID;
        int seatRow;
        char seatColumn;
        airplaneLinkedListSingly* next;
    };

    struct waitingListSelection {
        int PassengerID;
        string name;
        int SeatRow;
        char SeatColumn;
        string airplaneClass;
        waitingListSelection* next;
    };

    int passengerCount = 0;
    int airplaneCount = 0;
    int waitingCount = 0;

    passengerListSingly* headSingly = NULL;
    airplaneLinkedListSingly* planeHead = NULL;
    airplaneLinkedListSingly* planeTail = NULL;
    waitingListSelection* waitHead = NULL;
    waitingListSelection* waitTail = NULL;

    int nextPassengerID = 110000;

    size_t getProcessMemory() {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS_EX pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(),
            (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
            return pmc.WorkingSetSize;
        }
        return 0;
#else
        return 0;
#endif
    }

    void start();
    void menuLinkedListSingly();
    void loadData();
    void assignSeatSinglyLinkedList();
    void reservationLinkedListSingly();
    void cancellationLinkedListSingly();
    void seatLookupLinkedListSingly();
    void seatReportLinkedListSingly();
    void viewWaitingList();
    void quickSortSingly(passengerListSingly** headRef);
    void passengerManifest(int choice);
    void passengerManifestId(int choice);

    void start() {
        auto startLoad = chrono::high_resolution_clock::now();
        loadData();
        auto endLoad = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> loadDuration = endLoad - startLoad;

        cout << "\n[PERFORMANCE - loadData]\n";
        cout << "Time: " << loadDuration.count() << " ms\n";
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes\n";

        auto startAssign = chrono::high_resolution_clock::now();
        assignSeatSinglyLinkedList();
        auto endAssign = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> assignDuration = endAssign - startAssign;

        cout << "\n[PERFORMANCE - assignSeatSinglyLinkedList]\n";
        cout << "Time: " << assignDuration.count() << " ms\n";
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes\n";
    }

    void loadData() {
        ifstream file("flight_passenger_data.csv");
        if (!file) {
            cout << "Error: Cannot open dataset file.\n";
            return;
        }

        string line;
        getline(file, line);

        while (getline(file, line) && passengerCount < MAX_PASSENGERS) {
            stringstream ss(line);
            string tempID, pName, tempRow, pCol, pClass;

            getline(ss, tempID, ',');
            getline(ss, pName, ',');
            getline(ss, tempRow, ',');
            getline(ss, pCol, ',');
            getline(ss, pClass, ',');

            int pID = stoi(tempID);
            int pRow = stoi(tempRow);
            char pColChar = pCol[0];

            passengerListSingly* sNode = new passengerListSingly();
            sNode->PassengerID = pID;
            sNode->name = pName;
            sNode->SeatRow = pRow;
            sNode->SeatColumn = pColChar;
            sNode->airplaneClass = pClass;
            sNode->next = headSingly;
            headSingly = sNode;

            passengerCount++;
        }

        file.close();
        cout << "\nDataset loaded directly into Singly Linked Lists ("
            << passengerCount << " records).";
    }

    void assignSeatSinglyLinkedList() {
        planeHead = NULL;
        planeTail = NULL;
        airplaneCount = 0;

        while (waitHead != NULL) {
            waitingListSelection* temp = waitHead;
            waitHead = waitHead->next;
            delete temp;
        }
        waitTail = NULL;
        waitingCount = 0;

        passengerListSingly* currentPassenger = headSingly;

        while (currentPassenger != NULL) {
            bool assigned = false;
            int currentPlaneID = 0;

            while (!assigned && currentPlaneID < MAX_AIRPLANE) {
                bool seatTaken = false;

                if (planeHead != NULL) {
                    airplaneLinkedListSingly* search = planeHead;
                    do {
                        if (search->airplaneID == currentPlaneID &&
                            search->seatRow == currentPassenger->SeatRow &&
                            search->seatColumn == currentPassenger->SeatColumn) {
                            seatTaken = true;
                            break;
                        }
                        search = search->next;
                    } while (search != planeHead);
                }

                if (!seatTaken) {
                    airplaneLinkedListSingly* newNode = new airplaneLinkedListSingly();
                    newNode->airplaneID = currentPlaneID;
                    newNode->PassengerID = currentPassenger->PassengerID;
                    newNode->seatRow = currentPassenger->SeatRow;
                    newNode->seatColumn = currentPassenger->SeatColumn;

                    if (planeHead == NULL) {
                        planeHead = newNode;
                        planeHead->next = planeHead;
                        planeTail = planeHead;
                    }
                    else {
                        newNode->next = planeHead;
                        planeTail->next = newNode;
                        planeTail = newNode;
                    }

                    if (currentPlaneID >= airplaneCount) {
                        airplaneCount = currentPlaneID + 1;
                    }
                    assigned = true;
                }
                else {
                    currentPlaneID++;
                }
            }

            if (!assigned) {
                waitingListSelection* newNode = new waitingListSelection();
                newNode->PassengerID = currentPassenger->PassengerID;
                newNode->name = currentPassenger->name;
                newNode->SeatRow = currentPassenger->SeatRow;
                newNode->SeatColumn = currentPassenger->SeatColumn;
                newNode->airplaneClass = currentPassenger->airplaneClass;
                newNode->next = NULL;

                if (waitHead == NULL) {
                    waitHead = newNode;
                    waitTail = newNode;
                }
                else {
                    waitTail->next = newNode;
                    waitTail = newNode;
                }
                waitingCount++;
            }

            currentPassenger = currentPassenger->next;
        }

        cout << "\nCircular Linked List Assignment Complete. \nTotal Planes: " << airplaneCount;
        cout << "\nTotal Passengers in Waiting List: " << waitingCount << endl;
    }

    void menuLinkedListSingly() {
        start();
        int choice;
        while (true) {
            cout << "\n--- Singly Linked List-Based Seat Management ---\n";
            cout << "1. Seat Reservation\n";
            cout << "2. Seat Cancellation\n";
            cout << "3. Seat Lookup\n";
            cout << "4. Seat Report\n";
            cout << "5. View Waiting List\n";
            cout << "0. Back\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (cin.fail()) {
                cout << "[ERROR] Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            switch (choice) {
            case 1: reservationLinkedListSingly(); break;
            case 2: cancellationLinkedListSingly(); break;
            case 3: seatLookupLinkedListSingly(); break;
            case 4: seatReportLinkedListSingly(); break;
            case 5: viewWaitingList(); break;
            case 0: return;
            default: cout << "Invalid choice.\n";
            }
        }
    }

    void reservationLinkedListSingly() {
        cout << "\n--- [Circular Singly Linked List] New Reservation ---\n";

        int passengerId, seatRow;
        string name, classType;
        char seatCol;

        passengerId = nextPassengerID;
        cout << "Assigned Passenger ID: " << passengerId << endl;

        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);

        do {
            cout << "Enter Seat Row (1-30): ";
            cin >> seatRow;
            if (cin.fail()) {
                cout << "[ERROR] Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            if (seatRow < 1 || seatRow > 30) cout << "Invalid Row!\n";
        } while (seatRow < 1 || seatRow > 30);

        do {
            cout << "Enter Seat Column (A-F): ";
            cin >> seatCol;
            seatCol = toupper((unsigned char)seatCol);
            if (seatCol < 'A' || seatCol > 'F') cout << "Invalid Column!\n";
        } while (seatCol < 'A' || seatCol > 'F');

        auto startT = chrono::high_resolution_clock::now();

        if (seatRow <= 3) classType = "First";
        else if (seatRow <= 10) classType = "Business";
        else classType = "Economy";

        bool assigned = false;
        int currentPlaneID = 0;

        while (!assigned && currentPlaneID < MAX_AIRPLANE) {
            bool seatTaken = false;

            if (planeHead != NULL) {
                airplaneLinkedListSingly* search = planeHead;
                do {
                    if (search->airplaneID == currentPlaneID &&
                        search->seatRow == seatRow &&
                        search->seatColumn == seatCol) {
                        seatTaken = true;
                        break;
                    }
                    search = search->next;
                } while (search != planeHead);
            }

            if (!seatTaken) {
                airplaneLinkedListSingly* newNode = new airplaneLinkedListSingly();
                newNode->airplaneID = currentPlaneID;
                newNode->PassengerID = passengerId;
                newNode->seatRow = seatRow;
                newNode->seatColumn = seatCol;

                if (planeHead == NULL) {
                    planeHead = newNode;
                    planeHead->next = planeHead;
                    planeTail = planeHead;
                }
                else {
                    newNode->next = planeHead;
                    planeTail->next = newNode;
                    planeTail = newNode;
                }

                passengerListSingly* newPassenger = new passengerListSingly();
                newPassenger->PassengerID = passengerId;
                newPassenger->name = name;
                newPassenger->SeatRow = seatRow;
                newPassenger->SeatColumn = seatCol;
                newPassenger->airplaneClass = classType;
                newPassenger->next = headSingly;
                headSingly = newPassenger;

                if (currentPlaneID >= airplaneCount) airplaneCount = currentPlaneID + 1;

                nextPassengerID++;
                assigned = true;

                cout << "[SUCCESS] Successfully reserved seat " << seatRow << seatCol
                    << " on Airplane " << (currentPlaneID + 1) << "!\n";
            }
            else {
                currentPlaneID++;
            }
        }

        if (!assigned) {
            cout << "[INFO] No available seats in any airplane for " << seatRow << seatCol << endl;
            cout << "Adding to waiting list..." << endl;

            passengerListSingly* newPassenger = new passengerListSingly();
            newPassenger->PassengerID = passengerId;
            newPassenger->name = name;
            newPassenger->SeatRow = seatRow;
            newPassenger->SeatColumn = seatCol;
            newPassenger->airplaneClass = classType;
            newPassenger->next = headSingly;
            headSingly = newPassenger;

            waitingListSelection* newNode = new waitingListSelection();
            newNode->PassengerID = passengerId;
            newNode->name = name;
            newNode->SeatRow = seatRow;
            newNode->SeatColumn = seatCol;
            newNode->airplaneClass = classType;
            newNode->next = NULL;

            if (waitHead == NULL) {
                waitHead = newNode;
                waitTail = newNode;
            }
            else {
                waitTail->next = newNode;
                waitTail = newNode;
            }
            waitingCount++;
            nextPassengerID++;

            cout << "[WAITING LIST] You have been added to the waiting list. Position: " << waitingCount << endl;
        }

        auto endT = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> duration = endT - startT;

        cout << "\n------------------------------------------------\n";
        cout << "[TIME] Reservation took: " << duration.count() << " ms\n";
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes\n";
        cout << "------------------------------------------------" << endl;
    }

    void cancellationLinkedListSingly() {
        cout << "\n--- [Singly Linked List] Seat Cancellation ---\n";

        int passengerId;
        int cancelledFromPlane = -1;

        while (true) {
            cout << "Enter Passenger ID to cancel: ";
            cin >> passengerId;
            if (cin.fail()) {
                cout << "[ERROR] Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            else break;
        }

        auto startT = chrono::high_resolution_clock::now();

        bool foundInPlane = false;
        bool foundInWaiting = false;
        int seatRow = -1;
        char seatCol = ' ';

        if (planeHead != NULL) {
            airplaneLinkedListSingly* curr = planeHead, * prev = planeTail;
            do {
                if (curr->PassengerID == passengerId) {
                    foundInPlane = true;
                    cancelledFromPlane = curr->airplaneID;
                    seatRow = curr->seatRow;
                    seatCol = curr->seatColumn;

                    if (curr == planeHead && curr == planeTail) {
                        delete curr;
                        planeHead = NULL;
                        planeTail = NULL;
                    }
                    else {
                        prev->next = curr->next;
                        if (curr == planeHead) planeHead = prev->next;
                        if (curr == planeTail) planeTail = prev;
                        delete curr;
                    }
                    break;
                }
                prev = curr;
                curr = curr->next;
            } while (curr != planeHead);
        }

        if (!foundInPlane && waitHead != NULL) {
            waitingListSelection* curr = waitHead, * prev = NULL;
            while (curr != NULL) {
                if (curr->PassengerID == passengerId) {
                    foundInWaiting = true;
                    if (prev == NULL) {
                        waitHead = curr->next;
                        if (waitHead == NULL) waitTail = NULL;
                    }
                    else {
                        prev->next = curr->next;
                        if (curr == waitTail) waitTail = prev;
                    }
                    delete curr;
                    waitingCount--;
                    break;
                }
                prev = curr;
                curr = curr->next;
            }
        }

        if (foundInPlane) {
            cout << "[SUCCESS] Passenger " << passengerId << " cancelled from Airplane " << (cancelledFromPlane + 1)
                << " Seat " << seatRow << seatCol << endl;

            if (waitHead != NULL) {
                waitingListSelection* nextPassenger = waitHead;
                waitHead = waitHead->next;
                if (waitHead == NULL) waitTail = NULL;

                airplaneLinkedListSingly* newNode = new airplaneLinkedListSingly();
                newNode->airplaneID = cancelledFromPlane;
                newNode->PassengerID = nextPassenger->PassengerID;
                newNode->seatRow = seatRow;
                newNode->seatColumn = seatCol;

                if (planeHead == NULL) {
                    planeHead = newNode;
                    planeHead->next = planeHead;
                    planeTail = planeHead;
                }
                else {
                    newNode->next = planeHead;
                    planeTail->next = newNode;
                    planeTail = newNode;
                }

                cout << "[WAITING LIST] Passenger " << nextPassenger->PassengerID << " (" << nextPassenger->name
                    << ") moved from waiting list to Airplane " << (cancelledFromPlane + 1)
                    << " Seat " << seatRow << seatCol << endl;

                delete nextPassenger;
                waitingCount--;
            }

            passengerListSingly* pCurr = headSingly, * pPrev = NULL;
            while (pCurr != NULL) {
                if (pCurr->PassengerID == passengerId) {
                    if (pPrev == NULL) headSingly = pCurr->next;
                    else pPrev->next = pCurr->next;
                    delete pCurr;
                    break;
                }
                pPrev = pCurr;
                pCurr = pCurr->next;
            }
        }
        else if (foundInWaiting) {
            cout << "[SUCCESS] Passenger " << passengerId << " removed from Waiting List.\n";

            passengerListSingly* pCurr = headSingly, * pPrev = NULL;
            while (pCurr != NULL) {
                if (pCurr->PassengerID == passengerId) {
                    if (pPrev == NULL) headSingly = pCurr->next;
                    else pPrev->next = pCurr->next;
                    delete pCurr;
                    break;
                }
                pPrev = pCurr;
                pCurr = pCurr->next;
            }
        }
        else {
            cout << "[ERROR] Passenger ID " << passengerId << " not found in system or waiting list.\n";
        }

        auto endT = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> duration = endT - startT;

        cout << "\n------------------------------------------------" << endl;
        cout << "[TIME] Cancellation: " << duration.count() << " ms" << endl;
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes" << endl;
        cout << "------------------------------------------------" << endl;
    }

    void seatLookupLinkedListSingly() {
        cout << "\n--- [Singly Linked List] Seat Lookup ---\n";

        int passengerId;

        while (true) {
            cout << "Enter Passenger ID to search: ";
            cin >> passengerId;
            if (cin.fail()) {
                cout << "[ERROR] Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            else break;
        }

        auto startT = chrono::high_resolution_clock::now();

        string foundName = "", foundClass = "";
        int foundRow = -1, foundPlane = -1;
        char foundCol = ' ';
        bool found = false;

        passengerListSingly* pTemp = headSingly;
        while (pTemp != NULL) {
            if (pTemp->PassengerID == passengerId) {
                foundName = pTemp->name;
                foundClass = pTemp->airplaneClass;
                break;
            }
            pTemp = pTemp->next;
        }

        if (planeHead != NULL) {
            airplaneLinkedListSingly* aTemp = planeHead;
            do {
                if (aTemp->PassengerID == passengerId) {
                    foundRow = aTemp->seatRow;
                    foundCol = aTemp->seatColumn;
                    foundPlane = aTemp->airplaneID;
                    found = true;
                    break;
                }
                aTemp = aTemp->next;
            } while (aTemp != planeHead);
        }

        bool foundInWaiting = false;
        if (!found && waitHead != NULL) {
            waitingListSelection* wTemp = waitHead;
            int position = 1;
            while (wTemp != NULL) {
                if (wTemp->PassengerID == passengerId) {
                    foundInWaiting = true;
                    foundRow = wTemp->SeatRow;
                    foundCol = wTemp->SeatColumn;
                    cout << "\n>>> PASSENGER FOUND IN WAITING LIST <<<\n";
                    cout << "Passenger ID : " << passengerId << endl;
                    cout << "Name         : " << foundName << endl;
                    cout << "Position     : " << position << endl;
                    cout << "Desired Seat : " << foundRow << foundCol << endl;
                    cout << "Class        : " << foundClass << endl;
                    break;
                }
                wTemp = wTemp->next;
                position++;
            }
        }

        if (found) {
            cout << "\n>>> PASSENGER FOUND <<<\n";
            cout << "Passenger ID : " << passengerId << endl;
            cout << "Name         : " << foundName << endl;
            cout << "Airplane ID  : " << (foundPlane + 1) << endl;
            cout << "Seat         : " << foundRow << foundCol << endl;
            cout << "Class        : " << foundClass << endl;
        }
        else if (!foundInWaiting) {
            cout << "\n[ERROR] Passenger ID " << passengerId << " not found in the system.\n";
        }

        auto endT = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> duration = endT - startT;

        cout << "--------------------------------------" << endl;
        cout << "[TIME] Lookup Time   : " << duration.count() << " ms" << endl;
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes" << endl;
        cout << "--------------------------------------" << endl;
    }

    passengerListSingly* getTail(passengerListSingly* cur) {
        while (cur != NULL && cur->next != NULL) cur = cur->next;
        return cur;
    }

    passengerListSingly* partition(passengerListSingly* head, passengerListSingly* end,
        passengerListSingly** newHead, passengerListSingly** newEnd) {
        passengerListSingly* pivot = end;
        passengerListSingly* prev = NULL, * cur = head, * tail = pivot;

        while (cur != pivot) {
            if (cur->PassengerID < pivot->PassengerID) {
                if ((*newHead) == NULL) (*newHead) = cur;
                prev = cur;
                cur = cur->next;
            }
            else {
                if (prev) prev->next = cur->next;
                passengerListSingly* tmp = cur->next;
                cur->next = NULL;
                tail->next = cur;
                tail = cur;
                cur = tmp;
            }
        }

        if ((*newHead) == NULL) (*newHead) = pivot;
        (*newEnd) = tail;
        return pivot;
    }

    passengerListSingly* quickSortRecursive(passengerListSingly* head, passengerListSingly* end) {
        if (!head || head == end) return head;

        passengerListSingly* newHead = NULL, * newEnd = NULL;
        passengerListSingly* pivot = partition(head, end, &newHead, &newEnd);

        if (newHead != pivot) {
            passengerListSingly* tmp = newHead;
            while (tmp->next != pivot) tmp = tmp->next;
            tmp->next = NULL;

            newHead = quickSortRecursive(newHead, tmp);
            tmp = getTail(newHead);
            tmp->next = pivot;
        }

        pivot->next = quickSortRecursive(pivot->next, newEnd);
        return newHead;
    }

    void quickSortSingly(passengerListSingly** headRef) {
        (*headRef) = quickSortRecursive(*headRef, getTail(*headRef));
    }

    void passengerManifest(int choice) {
        auto manifestStart = chrono::high_resolution_clock::now();

        cout << "\n--- PASSENGER MANIFEST: AIRPLANE " << (choice + 1) << " ---\n";
        cout << "Seat \t | ID      | Name                 | Class\n";
        cout << "-------------------------------------------------------------\n";

        for (int r = 1; r <= ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                char currentCol = 'A' + c;
                airplaneLinkedListSingly* aTemp = planeHead;
                int foundPassengerID = -1;

                do {
                    if (aTemp->airplaneID == choice && aTemp->seatRow == r && aTemp->seatColumn == currentCol) {
                        foundPassengerID = aTemp->PassengerID;
                        break;
                    }
                    aTemp = aTemp->next;
                } while (aTemp != planeHead);

                if (foundPassengerID != -1) {
                    passengerListSingly* pTemp = headSingly;
                    while (pTemp != NULL) {
                        if (pTemp->PassengerID == foundPassengerID) {
                            printf("%d%c  \t | %-7d | %-20s | %s\n",
                                r, currentCol, pTemp->PassengerID,
                                pTemp->name.c_str(), pTemp->airplaneClass.c_str());
                            break;
                        }
                        pTemp = pTemp->next;
                    }
                }
            }
        }

        auto manifestEnd = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> manifestDuration = manifestEnd - manifestStart;

        cout << "\n[PERFORMANCE - Passenger Manifest]\n";
        cout << "Time: " << manifestDuration.count() << " ms\n";
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes\n";
    }

    void passengerManifestId(int choice) {
        auto manifestStart = chrono::high_resolution_clock::now();

        cout << "\n--- PASSENGER MANIFEST: AIRPLANE " << (choice + 1) << " (Sorted by ID) ---\n";
        cout << "ID \t\t|  Seat \t      | Name                 | Class\n";
        cout << "----------------------------------------------------------------------------\n";

        passengerListSingly* pTemp = headSingly;
        while (pTemp != NULL) {
            airplaneLinkedListSingly* aTemp = planeHead;
            if (aTemp != NULL) {
                do {
                    if (aTemp->PassengerID == pTemp->PassengerID && aTemp->airplaneID == choice) {
                        printf("%-15d | %d%c \t\t      | %-20s | %s\n",
                            pTemp->PassengerID, aTemp->seatRow, aTemp->seatColumn,
                            pTemp->name.c_str(), pTemp->airplaneClass.c_str());
                        break;
                    }
                    aTemp = aTemp->next;
                } while (aTemp != planeHead);
            }
            pTemp = pTemp->next;
        }

        auto manifestEnd = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> manifestDuration = manifestEnd - manifestStart;

        cout << "\n[PERFORMANCE - Passenger Manifest]\n";
        cout << "Time: " << manifestDuration.count() << " ms\n";
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes\n";
    }

    void seatReportLinkedListSingly() {
        auto startT = chrono::high_resolution_clock::now();

        if (planeHead == NULL) {
            cout << "No seats have been assigned yet.\n";
            auto endT = chrono::high_resolution_clock::now();
            chrono::duration<double, milli> duration = endT - startT;
            cout << "[TIME] Execution: " << duration.count() << " ms\n";
            return;
        }

        char sortChoice;
        int choice;
        while (true) {
            cout << "Enter Airplane ID (1-70): ";
            cin >> choice;
            if (cin.fail()) {
                cout << "[ERROR] Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            else if (choice < 1 || choice > 70) {
                cout << "Please enter Airplane ID between 1 - 70\n";
                continue;
            }
            else break;
        }
        choice--;

        auto chartStart = chrono::high_resolution_clock::now();

        cout << "\n--- SEATING CHART: AIRPLANE " << (choice + 1) << " ---\n";
        cout << "Row |    A   |    B   |    C   |    D   |    E   |    F   |\n";
        cout << "-------------------------------------------------------------\n";

        for (int r = 1; r <= ROWS; r++) {
            printf("%02d  |", r);
            for (int c = 0; c < COLS; c++) {
                char currentCol = 'A' + c;
                int foundID = -1;

                airplaneLinkedListSingly* temp = planeHead;
                do {
                    if (temp->airplaneID == choice && temp->seatRow == r && temp->seatColumn == currentCol) {
                        foundID = temp->PassengerID;
                        break;
                    }
                    temp = temp->next;
                } while (temp != planeHead);

                if (foundID == -1) cout << "  ----  |";
                else printf(" %5d |", foundID);
            }
            cout << "\n";
        }

        auto chartEnd = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> chartDuration = chartEnd - chartStart;

        cout << "\n[PERFORMANCE - Seating Chart]\n";
        cout << "Time: " << chartDuration.count() << " ms\n";
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes\n";

        cout << "\nWould you like to sort the manifest by Passenger ID using Quick Sort? (y/n): ";
        cin >> sortChoice;
        if (tolower((unsigned char)sortChoice) == 'y') {
            quickSortSingly(&headSingly);
            cout << "[INFO] Passenger list sorted by ID using Quick Sort.\n";
            passengerManifestId(choice);
        }
        else {
            passengerManifest(choice);
        }

        auto endT = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> duration = endT - startT;

        cout << "\n------------------------------------------------" << endl;
        cout << "[TIME] Report Generation: " << duration.count() << " ms" << endl;
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes" << endl;
        cout << "------------------------------------------------" << endl;
    }

    void viewWaitingList() {
        auto startT = chrono::high_resolution_clock::now();

        cout << "\n--- WAITING LIST QUEUE ---\n";
        cout << "Total Passengers in Waiting List: " << waitingCount << endl;

        if (waitHead == NULL) {
            cout << "Waiting list is currently empty.\n";
        }
        else {
            cout << "Pos | ID      | Name                 | Seat  | Class\n";
            cout << "-------------------------------------------------------------\n";
            waitingListSelection* temp = waitHead;
            int position = 1;
            while (temp != NULL) {
                printf("%-3d | %-7d | %-20s | %d%c  | %s\n",
                    position++, temp->PassengerID, temp->name.c_str(),
                    temp->SeatRow, temp->SeatColumn, temp->airplaneClass.c_str());
                temp = temp->next;
            }
        }

        auto endT = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> duration = endT - startT;

        cout << "\n------------------------------------------------\n";
        cout << "[TIME] View Waiting List: " << duration.count() << " ms\n";
        cout << "[MEMORY] System Usage: " << getProcessMemory() << " bytes\n";
        cout << "------------------------------------------------" << endl;
    }

    // ===== Entry for Singly system =====
    int run() {
        cout << "\n\nWelcome to Flight Reservation and Seating Management System (Singly)\n";
        menuLinkedListSingly();
        return 0;
    }

} // namespace SinglySystem


/* =========================================================================================
   MODULE 3: DOUBLY LINKED LIST SYSTEM (Your code; wrapped + entry function)
   ========================================================================================= */
namespace DoublySystem {

    using namespace std;
    using namespace std::chrono;

    typedef struct Booking {
        string passengerID;
        string name;
        int seatRow;
        char seatCol;
        string seatClass;
        int seatNo;
        struct Booking* next;
        struct Booking* prev;
    } Booking;

    typedef struct Airplane {
        bool occupied[181];
        int filledCount;

        Booking* bhead;
        Booking* btail;

        struct Airplane* next;
        struct Airplane* prev;
    } Airplane;

    Airplane* ahead = NULL;
    Airplane* atail = NULL;
    Airplane* nextPlaneForSeat[181];
    bool g_loaded = false;
    double g_initialLoadMs = -1.0;

    Booking* whead = NULL;
    Booking* wtail = NULL;
    int waitingCount = 0;

    int colIndex(char c) {
        c = (char)toupper((unsigned char)c);
        if (c < 'A' || c > 'F') return -1;
        return (c - 'A') + 1;
    }

    int seatNumber(int row, char col) {
        int ci = colIndex(col);
        if (row < 1 || row > 30 || ci == -1) return -1;
        return (row - 1) * 6 + ci;
    }

    string classFromRow(int row) {
        if (row >= 1 && row <= 3) return "First";
        if (row >= 4 && row <= 10) return "Business";
        if (row >= 11 && row <= 30) return "Economy";
        return "Unknown";
    }

    void clearBadInput() {
        cin.clear();
        cin.ignore(100000, '\n');
    }

    bool readNonEmptyString(const string& prompt, string& out) {
        cout << prompt;
        cin >> out;
        if (cin.fail() || out.empty()) {
            clearBadInput();
            return false;
        }
        return true;
    }

    bool readIntInRange(const string& prompt, int& out, int lo, int hi) {
        cout << prompt;
        cin >> out;
        if (cin.fail()) {
            clearBadInput();
            return false;
        }
        if (out < lo || out > hi) return false;
        return true;
    }

    bool readSeatCol(const string& prompt, char& out) {
        cout << prompt;
        cin >> out;
        if (cin.fail()) {
            clearBadInput();
            return false;
        }
        out = (char)toupper((unsigned char)out);
        return (out >= 'A' && out <= 'F');
    }

    Airplane* appendNewAirplane() {
        Airplane* p = new Airplane;

        p->filledCount = 0;
        for (int i = 1; i <= 180; i++) p->occupied[i] = false;

        p->bhead = p->btail = NULL;

        p->next = NULL;
        p->prev = NULL;

        if (ahead == NULL) {
            ahead = atail = p;
        }
        else {
            atail->next = p;
            p->prev = atail;
            atail = p;
        }
        return p;
    }

    void appendBookingToPlane(Airplane* plane, const Booking& src) {
        Booking* b = new Booking;
        *b = src;
        b->next = NULL;
        b->prev = NULL;

        if (plane->bhead == NULL) {
            plane->bhead = plane->btail = b;
        }
        else {
            plane->btail->next = b;
            b->prev = plane->btail;
            plane->btail = b;
        }
    }

    void assignBookingToAirplanes(const Booking& b) {
        int s = b.seatNo;
        if (s < 1 || s > 180) return;

        Airplane* p = nextPlaneForSeat[s];
        if (p == NULL) p = ahead;

        if (p == NULL) p = appendNewAirplane();

        while (p != NULL && (p->filledCount == 180 || p->occupied[s])) {
            p = p->next;
        }

        if (p == NULL) p = appendNewAirplane();

        p->occupied[s] = true;
        p->filledCount++;
        appendBookingToPlane(p, b);

        nextPlaneForSeat[s] = p;
    }

    Booking* lookupPassenger(const string& id, Airplane** outPlane) {
        Airplane* p = ahead;
        while (p) {
            Booking* b = p->bhead;
            while (b) {
                if (b->passengerID == id) {
                    if (outPlane) *outPlane = p;
                    return b;
                }
                b = b->next;
            }
            p = p->next;
        }
        return NULL;
    }

    bool existsInMain(const string& id) {
        return (lookupPassenger(id, NULL) != NULL);
    }

    bool existsInWaiting(const string& id) {
        Booking* b = whead;
        while (b) {
            if (b->passengerID == id) return true;
            b = b->next;
        }
        return false;
    }

    bool existsAnywhere(const string& id) {
        return existsInMain(id) || existsInWaiting(id);
    }

    string makeUniqueID(string base) {
        if (!existsAnywhere(base)) return base;
        int k = 1;
        while (true) {
            string candidate = base + "_" + to_string(k);
            if (!existsAnywhere(candidate)) return candidate;
            k++;
        }
    }

    void ensureLoaded(const string& csvFile, bool silent = false) {
        if (g_loaded) return;

        for (int i = 1; i <= 180; i++) nextPlaneForSeat[i] = NULL;

        FILE* fp = fopen(csvFile.c_str(), "r");
        if (!fp) {
            if (!silent) cout << "Cannot open file: " << csvFile << "\n";
            return;
        }

        char line[2048];
        fgets(line, sizeof(line), fp);

        while (fgets(line, sizeof(line), fp)) {
            string row = line;
            stringstream ss(row);

            string passengerID, name, seatRowStr, seatColStr, seatClassIgnored;

            getline(ss, passengerID, ',');
            getline(ss, name, ',');
            getline(ss, seatRowStr, ',');
            getline(ss, seatColStr, ',');
            getline(ss, seatClassIgnored, '\n');

            if (passengerID.empty() || seatRowStr.empty() || seatColStr.empty())
                continue;

            int r = atoi(seatRowStr.c_str());
            char c = seatColStr.empty() ? ' ' : seatColStr[0];

            int sn = seatNumber(r, c);
            if (sn == -1) continue;

            Booking b;
            b.passengerID = passengerID;
            b.name = name;
            b.seatRow = r;
            b.seatCol = c;
            b.seatNo = sn;
            b.seatClass = classFromRow(r);

            assignBookingToAirplanes(b);
        }

        fclose(fp);
        g_loaded = true;

        if (!silent) cout << "Loaded full CSV into airplanes.\n";
    }

    void printMemoryUsage() {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS_EX pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(),
            (PROCESS_MEMORY_COUNTERS*)&pmc,
            sizeof(pmc))) {
            cout << "Memory usage (bytes): WorkingSet = " << (unsigned long long)pmc.WorkingSetSize
                << ", Private = " << (unsigned long long)pmc.PrivateUsage << "\n";
        }
        else {
            cout << "Memory usage: (cannot read)\n";
        }
#else
        cout << "Memory usage: (not supported)\n";
#endif
    }

    void printExecTime(const high_resolution_clock::time_point& start,
        const high_resolution_clock::time_point& end) {
        double ms = duration<double, milli>(end - start).count();
        cout << "\nExecution time: " << fixed << setprecision(8) << ms << " ms\n";
        printMemoryUsage();
    }

    void displayFullAirplanesWithPassengers() {
        if (ahead == NULL) {
            cout << "No airplanes loaded.\n";
            return;
        }

        auto start = high_resolution_clock::now();

        int airplaneIndex = 1;
        Airplane* p = ahead;

        while (p != NULL) {
            cout << "\n==============================\n";
            cout << "Airplane #" << airplaneIndex
                << "  Seats Filled: " << p->filledCount << "/180\n";
            cout << "==============================\n";

            if (p->bhead == NULL) {
                cout << "(No passengers in this airplane)\n";
            }
            else {
                Booking* b = p->bhead;
                while (b != NULL) {
                    cout << "ID: " << b->passengerID
                        << ", Name: " << b->name
                        << ", Seat: " << b->seatRow << (char)toupper((unsigned char)b->seatCol)
                        << " (No " << b->seatNo << ")"
                        << ", Class: " << b->seatClass
                        << "\n";
                    b = b->next;
                }
            }

            airplaneIndex++;
            p = p->next;
        }

        auto end = high_resolution_clock::now();
        printExecTime(start, end);
    }

    void lookupPassengerUI() {
        string id;
        cout << "Enter PassengerID to lookup: ";
        cin >> id;
        if (cin.fail() || id.empty()) { clearBadInput(); cout << "Invalid ID.\n"; return; }

        auto start = high_resolution_clock::now();
        Airplane* plane = NULL;
        Booking* found = lookupPassenger(id, &plane);
        auto end = high_resolution_clock::now();

        if (!found) {
            cout << "Passenger not found.\n";
            printExecTime(start, end);
            return;
        }

        cout << "FOUND:\n";
        cout << "ID: " << found->passengerID << "\n";
        cout << "Name: " << found->name << "\n";
        cout << "Seat: " << found->seatRow << (char)toupper((unsigned char)found->seatCol) << " (No " << found->seatNo << ")\n";
        cout << "Class: " << found->seatClass << "\n";

        printExecTime(start, end);
    }

    void filterByClassAndSeat() {
        string cls;
        int seatRow;
        char seatCol;

        cout << "Enter Class (First/Business/Economy): ";
        cin >> cls;
        if (cin.fail() || cls.empty()) { clearBadInput(); cout << "Invalid class.\n"; return; }

        if (!readIntInRange("Enter SeatRow (1..30): ", seatRow, 1, 30)) {
            cout << "Invalid SeatRow.\n";
            return;
        }
        if (!readSeatCol("Enter SeatColumn (A..F): ", seatCol)) {
            cout << "Invalid SeatColumn.\n";
            return;
        }

        int s = seatNumber(seatRow, seatCol);
        if (s == -1) {
            cout << "Invalid seat.\n";
            return;
        }

        auto start = high_resolution_clock::now();

        bool any = false;
        int airplaneIndex = 1;
        Airplane* p = ahead;

        while (p) {
            Booking* b = p->bhead;
            while (b) {
                if (b->seatNo == s && b->seatClass == cls) {
                    cout << "Airplane #" << airplaneIndex
                        << " -> ID: " << b->passengerID
                        << ", Name: " << b->name
                        << ", Seat: " << b->seatRow << (char)toupper((unsigned char)b->seatCol)
                        << ", Class: " << b->seatClass << "\n";
                    any = true;
                }
                b = b->next;
            }
            airplaneIndex++;
            p = p->next;
        }

        if (!any) cout << "No results found.\n";

        auto end = high_resolution_clock::now();
        printExecTime(start, end);
    }

    bool deletePassengerByID(const string& id) {
        Airplane* p = ahead;
        while (p) {
            Booking* b = p->bhead;
            while (b) {
                if (b->passengerID == id) {
                    if (b->prev) b->prev->next = b->next;
                    else p->bhead = b->next;

                    if (b->next) b->next->prev = b->prev;
                    else p->btail = b->prev;

                    int s = b->seatNo;
                    if (s >= 1 && s <= 180 && p->occupied[s]) {
                        p->occupied[s] = false;
                        p->filledCount--;
                        nextPlaneForSeat[s] = ahead;
                    }

                    delete b;
                    return true;
                }
                b = b->next;
            }
            p = p->next;
        }
        return false;
    }

    void deletePassengerUI() {
        string id;
        cout << "Enter PassengerID to delete: ";
        cin >> id;
        if (cin.fail() || id.empty()) { clearBadInput(); cout << "Invalid ID.\n"; return; }

        auto start = high_resolution_clock::now();
        bool ok = deletePassengerByID(id);
        auto end = high_resolution_clock::now();

        if (ok) cout << "Deleted successfully.\n";
        else cout << "Passenger not found.\n";

        printExecTime(start, end);
    }

    void updatePassengerUI() {
        string id;
        cout << "Enter PassengerID to update: ";
        cin >> id;
        if (cin.fail() || id.empty()) { clearBadInput(); cout << "Invalid ID.\n"; return; }

        Airplane* plane = NULL;
        Booking* found = lookupPassenger(id, &plane);
        if (!found) {
            cout << "Passenger not found.\n";
            return;
        }

        string newName;
        int newRow;
        char newCol;

        cout << "Enter new Name (one word): ";
        cin >> newName;
        if (cin.fail() || newName.empty()) { clearBadInput(); cout << "Invalid name.\n"; return; }

        if (!readIntInRange("Enter new SeatRow (1..30): ", newRow, 1, 30)) {
            cout << "Invalid new SeatRow.\n";
            return;
        }
        if (!readSeatCol("Enter new SeatColumn (A..F): ", newCol)) {
            cout << "Invalid new SeatColumn.\n";
            return;
        }

        int newSeatNo = seatNumber(newRow, newCol);
        if (newSeatNo == -1) {
            cout << "Invalid new seat.\n";
            return;
        }

        auto start = high_resolution_clock::now();

        bool ok = deletePassengerByID(id);
        if (!ok) {
            auto end = high_resolution_clock::now();
            cout << "Update failed.\n";
            printExecTime(start, end);
            return;
        }

        Booking b;
        b.passengerID = id;
        b.name = newName;
        b.seatRow = newRow;
        b.seatCol = newCol;
        b.seatNo = newSeatNo;
        b.seatClass = classFromRow(newRow);

        if (!g_loaded) {
            for (int i = 1; i <= 180; i++) nextPlaneForSeat[i] = NULL;
            g_loaded = true;
        }

        assignBookingToAirplanes(b);

        auto end = high_resolution_clock::now();
        cout << "Updated successfully.\n";
        printExecTime(start, end);
    }

    void createManualBooking() {
        Booking b;

        if (!readNonEmptyString("Enter PassengerID: ", b.passengerID)) {
            cout << "Invalid PassengerID.\n";
            return;
        }

        string original = b.passengerID;
        b.passengerID = makeUniqueID(b.passengerID);
        if (b.passengerID != original) {
            cout << "PassengerID already exists. Reassigned to: " << b.passengerID << "\n";
        }

        cout << "Enter Name (one word): ";
        cin >> b.name;
        if (cin.fail() || b.name.empty()) { clearBadInput(); cout << "Invalid name.\n"; return; }

        if (!readIntInRange("Enter SeatRow (1..30): ", b.seatRow, 1, 30)) {
            cout << "Invalid SeatRow.\n";
            return;
        }
        if (!readSeatCol("Enter SeatColumn (A..F): ", b.seatCol)) {
            cout << "Invalid SeatColumn.\n";
            return;
        }

        b.seatNo = seatNumber(b.seatRow, b.seatCol);
        if (b.seatNo == -1) {
            cout << "Invalid seat.\n";
            return;
        }

        b.seatClass = classFromRow(b.seatRow);

        auto start = high_resolution_clock::now();

        if (!g_loaded) {
            for (int i = 1; i <= 180; i++) nextPlaneForSeat[i] = NULL;
            g_loaded = true;
        }

        assignBookingToAirplanes(b);

        auto end = high_resolution_clock::now();
        cout << "Booking added (assigned to an airplane).\n";
        cout << "Auto Class: " << b.seatClass << "\n";
        printExecTime(start, end);
    }

    void appendToWaitingList(const Booking& src) {
        Booking* b = new Booking;
        *b = src;
        b->next = NULL;
        b->prev = NULL;

        if (whead == NULL) whead = wtail = b;
        else {
            wtail->next = b;
            b->prev = wtail;
            wtail = b;
        }
        waitingCount++;
    }

    void displayWaitingList() {
        if (!whead) {
            cout << "Waiting list is empty.\n";
            return;
        }

        auto start = high_resolution_clock::now();

        cout << "\n===== WAITING (PRE-BOOKING) LIST =====\n";
        Booking* b = whead;
        while (b) {
            cout << "ID: " << b->passengerID
                << ", Name: " << b->name
                << ", Seat: " << b->seatRow << (char)toupper((unsigned char)b->seatCol)
                << " (No " << b->seatNo << ")"
                << ", Class: " << b->seatClass << "\n";
            b = b->next;
        }
        cout << "Total waiting: " << waitingCount << "\n";

        auto end = high_resolution_clock::now();
        printExecTime(start, end);
    }

    void removeWaitingNode(Booking* b) {
        if (!b) return;

        if (b->prev) b->prev->next = b->next;
        else whead = b->next;

        if (b->next) b->next->prev = b->prev;
        else wtail = b->prev;

        delete b;
        waitingCount--;
    }

    bool confirmWaitingBookingByID(const string& id) {
        Booking* b = whead;
        while (b) {
            if (b->passengerID == id) {
                Booking confirmed = *b;
                removeWaitingNode(b);

                if (!g_loaded) {
                    for (int i = 1; i <= 180; i++) nextPlaneForSeat[i] = NULL;
                    g_loaded = true;
                }

                assignBookingToAirplanes(confirmed);
                return true;
            }
            b = b->next;
        }
        return false;
    }

    void createPreBookingUI() {
        Booking b;

        if (!readNonEmptyString("Enter PassengerID: ", b.passengerID)) {
            cout << "Invalid PassengerID.\n";
            return;
        }

        string original = b.passengerID;
        b.passengerID = makeUniqueID(b.passengerID);
        if (b.passengerID != original) {
            cout << "PassengerID already exists. Reassigned to: " << b.passengerID << "\n";
        }

        cout << "Enter Name (one word): ";
        cin >> b.name;
        if (cin.fail() || b.name.empty()) { clearBadInput(); cout << "Invalid name.\n"; return; }

        if (!readIntInRange("Enter SeatRow (1..30): ", b.seatRow, 1, 30)) {
            cout << "Invalid SeatRow.\n";
            return;
        }
        if (!readSeatCol("Enter SeatColumn (A..F): ", b.seatCol)) {
            cout << "Invalid SeatColumn.\n";
            return;
        }

        b.seatNo = seatNumber(b.seatRow, b.seatCol);
        if (b.seatNo == -1) {
            cout << "Invalid seat.\n";
            return;
        }

        b.seatClass = classFromRow(b.seatRow);

        auto start = high_resolution_clock::now();
        appendToWaitingList(b);
        auto end = high_resolution_clock::now();

        cout << "Pre-booking added to WAITING list.\n";
        cout << "Auto Class: " << b.seatClass << "\n";
        printExecTime(start, end);
    }

    void confirmPreBookingUI(const string& csvFile) {
        ensureLoaded(csvFile, true);

        string id;
        cout << "Enter PassengerID to CONFIRM from waiting list: ";
        cin >> id;
        if (cin.fail() || id.empty()) { clearBadInput(); cout << "Invalid ID.\n"; return; }

        if (existsInMain(id)) {
            cout << "This PassengerID already exists in MAIN bookings.\n";
            return;
        }

        auto start = high_resolution_clock::now();
        bool ok = confirmWaitingBookingByID(id);
        auto end = high_resolution_clock::now();

        if (ok) cout << "Confirmed and moved to MAIN bookings.\n";
        else cout << "Passenger not found in WAITING list.\n";

        printExecTime(start, end);
    }

    // Merge sort helpers
    Booking* splitList(Booking* head) {
        if (!head || !head->next) return nullptr;

        Booking* slow = head;
        Booking* fast = head;

        while (fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        Booking* second = slow->next;
        slow->next = nullptr;
        if (second) second->prev = nullptr;
        return second;
    }

    Booking* mergeSortedByID(Booking* a, Booking* b) {
        if (!a) return b;
        if (!b) return a;

        if (a->passengerID <= b->passengerID) {
            a->next = mergeSortedByID(a->next, b);
            if (a->next) a->next->prev = a;
            a->prev = nullptr;
            return a;
        }
        else {
            b->next = mergeSortedByID(a, b->next);
            if (b->next) b->next->prev = b;
            b->prev = nullptr;
            return b;
        }
    }

    Booking* mergeSortBookingsByID(Booking* head) {
        if (!head || !head->next) return head;
        Booking* second = splitList(head);
        head = mergeSortBookingsByID(head);
        second = mergeSortBookingsByID(second);
        return mergeSortedByID(head, second);
    }

    Booking* getTail(Booking* head) {
        if (!head) return nullptr;
        Booking* t = head;
        while (t->next) t = t->next;
        return t;
    }

    void sortPlaneBookingsByID(Airplane* plane) {
        if (!plane || !plane->bhead) return;
        plane->bhead = mergeSortBookingsByID(plane->bhead);
        plane->btail = getTail(plane->bhead);
    }

    int countAirplanes() {
        int c = 0;
        Airplane* p = ahead;
        while (p) { c++; p = p->next; }
        return c;
    }

    Airplane* getAirplaneByNumber(int number) {
        if (number < 1) return nullptr;
        int idx = 1;
        Airplane* p = ahead;
        while (p) {
            if (idx == number) return p;
            idx++;
            p = p->next;
        }
        return nullptr;
    }

    void displayPassengersForPlane(Airplane* plane, int planeNumber) {
        if (!plane) return;

        cout << "\n==============================\n";
        cout << "Airplane #" << planeNumber << " - Passenger List\n";
        cout << "Seats Filled: " << plane->filledCount << "/180\n";
        cout << "==============================\n";

        if (!plane->bhead) {
            cout << "(No passengers in this airplane)\n";
            return;
        }

        Booking* b = plane->bhead;
        while (b) {
            cout << "ID: " << b->passengerID
                << ", Name: " << b->name
                << ", Row: " << b->seatRow
                << ", Col: " << (char)toupper((unsigned char)b->seatCol)
                << ", SeatNo: " << b->seatNo
                << ", Class: " << b->seatClass
                << "\n";
            b = b->next;
        }
    }

    void airplaneReportSpecificPlaneUI() {
        if (!ahead) {
            cout << "No airplanes loaded.\n";
            return;
        }

        int total = countAirplanes();
        cout << "Enter Airplane Number (1.." << total << "): ";
        int num;
        cin >> num;
        if (cin.fail()) { clearBadInput(); cout << "Invalid input.\n"; return; }
        if (num < 1 || num > total) { cout << "Invalid airplane number.\n"; return; }

        Airplane* plane = getAirplaneByNumber(num);
        if (!plane) {
            cout << "Invalid airplane number.\n";
            return;
        }

        char ans;
        cout << "Do you want to sort passengers by PassengerID before display? (Y/N): ";
        cin >> ans;
        if (cin.fail()) { clearBadInput(); cout << "Invalid input.\n"; return; }

        auto start = high_resolution_clock::now();

        if (tolower((unsigned char)ans) == 'y') {
            sortPlaneBookingsByID(plane);
        }

        displayPassengersForPlane(plane, num);

        auto end = high_resolution_clock::now();

        if (tolower((unsigned char)ans) == 'y') cout << "Sorted by PassengerID.\n";
        else cout << "No sorting applied.\n";

        printExecTime(start, end);
    }

    void freeAll() {
        Airplane* p = ahead;
        while (p) {
            Booking* b = p->bhead;
            while (b) {
                Booking* bn = b->next;
                delete b;
                b = bn;
            }
            Airplane* pn = p->next;
            delete p;
            p = pn;
        }
        ahead = atail = NULL;
        g_loaded = false;

        Booking* wb = whead;
        while (wb) {
            Booking* wn = wb->next;
            delete wb;
            wb = wn;
        }
        whead = wtail = NULL;
        waitingCount = 0;
    }

    // ===== Entry for Doubly system (your main body moved here unchanged) =====
    int run() {
        int choice;
        string csvFile = "flight_passenger_data.csv";

        auto loadStart = high_resolution_clock::now();
        ensureLoaded(csvFile, true);
        auto loadEnd = high_resolution_clock::now();
        g_initialLoadMs = duration<double, milli>(loadEnd - loadStart).count();

        do {
#ifdef _WIN32
            system("cls");
#endif
            cout << "===== AIRPLANE BOOKING SYSTEM (DLL) =====\n";
            if (g_initialLoadMs >= 0.0) {
                cout << "Initial CSV load time: " << fixed << setprecision(8) << g_initialLoadMs << " ms\n";
            }

            cout << "1) CREATE (Manual Add Booking -> MAIN) [AUTO class + ID reassignment]\n";
            cout << "2) PRE-BOOKING (Add to Waiting List)   [AUTO class + ID reassignment]\n";
            cout << "3) LOOKUP Passenger (by ID)\n";
            cout << "4) FILTER (by Class + Seat)\n";
            cout << "5) LISTING (MAIN)\n";
            cout << "6) LISTING (WAITING / PRE-BOOKING)\n";
            cout << "7) DELETE (by ID)\n";
            cout << "8) UPDATE (by ID) [AUTO class]\n";
            cout << "9) CONFIRM PRE-BOOKING (Waiting -> MAIN)\n";
            cout << "10) AIRPLANE REPORT (Enter airplane number + optional sort)\n";
            cout << "12) EXIT\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (cin.fail()) {
                clearBadInput();
                cout << "Invalid choice.\n";
#ifdef _WIN32
                system("pause");
#endif
                continue;
            }

            switch (choice) {
            case 1:  createManualBooking(); break;
            case 2:  createPreBookingUI(); break;
            case 3:  lookupPassengerUI(); break;
            case 4:  filterByClassAndSeat(); break;
            case 5:  displayFullAirplanesWithPassengers(); break;
            case 6:  displayWaitingList(); break;
            case 7:  deletePassengerUI(); break;
            case 8:  updatePassengerUI(); break;
            case 9:  confirmPreBookingUI(csvFile); break;
            case 10: airplaneReportSpecificPlaneUI(); break;
            case 12: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n"; break;
            }

#ifdef _WIN32
            if (choice >= 1 && choice <= 10) system("pause");
#endif

        } while (choice != 12);

        freeAll();
        return 0;
    }

} // namespace DoublySystem


/* =========================================================================================
   ONE GLOBAL MAIN MENU (UNIFIED)
   ========================================================================================= */
int main() {
    int choice;

    while (true) {
        cout << "\n===========================================\n";
        cout << "  COMBINED FLIGHT SYSTEM (ONE FILE)\n";
        cout << "===========================================\n";
        cout << "1) Array Module\n";
        cout << "2) Singly Linked List Module\n";
        cout << "3) Doubly Linked List Module\n";
        cout << "0) Exit\n";
        cout << "Choose: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[ERROR] Invalid input.\n";
            continue;
        }

        switch (choice) {
        case 1: ArraySystem::run(); break;
        case 2: SinglySystem::run(); break;
        case 3: DoublySystem::run(); break;
        case 0: return 0;
        default:
            cout << "Invalid.\n";
            break;
        }
    }
}