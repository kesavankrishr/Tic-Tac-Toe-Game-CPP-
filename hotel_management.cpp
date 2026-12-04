// Hotel Management System - C++ (file handling based)
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

struct Room {
    int no;
    string type;
    int price;      // per day
    bool booked;
};

struct Customer {
    string name, phone;
    int roomNo;
    string checkIn, checkOut;
    int days;
};

const string ROOM_FILE = "rooms.txt";
const string CUST_FILE = "customers.txt";
const double GST = 0.12;

vector<Room> rooms;
vector<Customer> customers;

// ---------- File handling ----------
void saveRooms() {
    ofstream f(ROOM_FILE);
    for (auto &r : rooms)
        f << r.no << ' ' << r.type << ' ' << r.price << ' ' << r.booked << '\n';
}

void saveCustomers() {
    ofstream f(CUST_FILE);
    for (auto &c : customers)
        f << c.name << '|' << c.phone << '|' << c.roomNo << '|'
          << c.checkIn << '|' << c.checkOut << '|' << c.days << '\n';
}

void loadRooms() {
    ifstream f(ROOM_FILE);
    Room r;
    while (f >> r.no >> r.type >> r.price >> r.booked) rooms.push_back(r);
    if (rooms.empty()) {  // first run: default rooms
        rooms = {{101, "Single", 1000, false},
                 {102, "Double", 1800, false},
                 {103, "Deluxe", 2500, false},
                 {104, "Suite", 4000, false}};
        saveRooms();
    }
}

void loadCustomers() {
    ifstream f(CUST_FILE);
    string line;
    while (getline(f, line)) {
        vector<string> p;
        string t;
        for (char ch : line) {
            if (ch == '|') { p.push_back(t); t.clear(); }
            else t += ch;
        }
        p.push_back(t);
        if (p.size() == 6)
            customers.push_back({p[0], p[1], stoi(p[2]), p[3], p[4], stoi(p[5])});
    }
}

// ---------- Input helpers ----------
int readInt(const string &msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return x; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number.\n";
    }
}

string readLine(const string &msg) {
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

Room *findRoom(int no) {
    for (auto &r : rooms) if (r.no == no) return &r;
    return nullptr;
}

int findCustomer(int roomNo) {
    for (size_t i = 0; i < customers.size(); i++)
        if (customers[i].roomNo == roomNo) return (int)i;
    return -1;
}

// ---------- Features ----------
void viewAvailableRooms() {
    cout << "\n--- Available Rooms ---\n";
    cout << left << setw(10) << "Room No" << setw(12) << "Type" << setw(10) << "Price/Day" << "Status\n";
    for (auto &r : rooms)
        cout << left << setw(10) << r.no << setw(12) << r.type << setw(10) << r.price
             << (r.booked ? "Booked" : "Available") << '\n';
}

void bookRoom() {
    viewAvailableRooms();
    int no = readInt("\nEnter room number to book: ");
    Room *r = findRoom(no);
    if (!r) { cout << "Room not found.\n"; return; }
    if (r->booked) { cout << "Room is already booked.\n"; return; }

    Customer c;
    c.name = readLine("Customer name: ");
    c.phone = readLine("Phone: ");
    c.roomNo = no;
    c.checkIn = readLine("Check-in date (DD-MM-YYYY): ");
    c.checkOut = readLine("Check-out date (DD-MM-YYYY): ");
    do { c.days = readInt("Number of days: "); } while (c.days <= 0);

    r->booked = true;
    customers.push_back(c);
    saveRooms();
    saveCustomers();
    cout << "Room " << no << " booked successfully for " << c.name << ".\n";
}

void viewCustomers() {
    cout << "\n--- Customer Details ---\n";
    if (customers.empty()) { cout << "No customers found.\n"; return; }
    for (auto &c : customers) {
        cout << "Name      : " << c.name << '\n'
             << "Phone     : " << c.phone << '\n'
             << "Room No.  : " << c.roomNo << '\n'
             << "Check-in  : " << c.checkIn << '\n'
             << "Check-out : " << c.checkOut << '\n'
             << "Days      : " << c.days << "\n----------------------\n";
    }
}

void generateBill() {
    int no = readInt("Enter room number for bill: ");
    int idx = findCustomer(no);
    Room *r = findRoom(no);
    if (idx < 0 || !r) { cout << "No booking found for that room.\n"; return; }

    Customer &c = customers[idx];
    double sub = (double)r->price * c.days;
    double tax = sub * GST;
    cout << fixed << setprecision(2);
    cout << "\n======== BILL SUMMARY ========\n"
         << "Customer  : " << c.name << '\n'
         << "Room Type : " << r->type << " (Room " << r->no << ")\n"
         << "Days      : " << c.days << '\n'
         << "Price/Day : Rs. " << r->price << '\n'
         << "Subtotal  : Rs. " << sub << '\n'
         << "GST (12%) : Rs. " << tax << '\n'
         << "TOTAL     : Rs. " << sub + tax << '\n'
         << "==============================\n";

    string ans = readLine("Check out this customer now? (y/n): ");
    if (ans == "y" || ans == "Y") {
        r->booked = false;
        customers.erase(customers.begin() + idx);
        saveRooms();
        saveCustomers();
        cout << "Checked out. Room is now available.\n";
    }
}

int main() {
    loadRooms();
    loadCustomers();

    while (true) {
        cout << "\n====== HOTEL MANAGEMENT SYSTEM ======\n"
             << "1. Book Room\n"
             << "2. View Available Rooms\n"
             << "3. Customer Details\n"
             << "4. Generate Bill\n"
             << "5. Exit System\n";
        int ch = readInt("Enter your choice: ");
        switch (ch) {
            case 1: bookRoom(); break;
            case 2: viewAvailableRooms(); break;
            case 3: viewCustomers(); break;
            case 4: generateBill(); break;
            case 5: cout << "Thank you! Data saved. Goodbye.\n"; return 0;
            default: cout << "Invalid choice. Try again.\n";
        }
    }
}
