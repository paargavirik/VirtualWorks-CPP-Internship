#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Hotel {
    int roomNo;
    string name;
    string phone;
    int days;
    double ratePerDay;

public:
    void bookRoom() {
        ofstream outFile("hotel_records.txt", ios::app);
        cout << "\n--- Book a Room ---" << endl;
        cout << "Enter Room Number (e.g., 101-110): ";
        cin >> roomNo;
        cin.ignore();
        cout << "Enter Customer Name: ";
        getline(cin, name);
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        cout << "Enter Number of Days: ";
        cin >> days;
        cout << "Enter Room Rate per Day (INR): ";
        cin >> ratePerDay;

        outFile << roomNo << "|" << name << "|" << phone << "|" << days << "|" << ratePerDay << endl;
        outFile.close();
        cout << "Room " << roomNo << " booked successfully!" << endl;
    }

    void viewCustomerDetails() {
        ifstream inFile("hotel_records.txt");
        if (!inFile) {
            cout << "\nNo booking records found!" << endl;
            return;
        }

        string line;
        cout << "\n--- All Customer Bookings ---" << endl;
        bool found = false;
        while (getline(inFile, line)) {
            if (!line.empty()) {
                found = true;
                size_t p1 = line.find('|');
                size_t p2 = line.find('|', p1 + 1);
                size_t p3 = line.find('|', p2 + 1);
                size_t p4 = line.find('|', p3 + 1);

                string rNo = line.substr(0, p1);
                string cName = line.substr(p1 + 1, p2 - p1 - 1);
                string cPhone = line.substr(p2 + 1, p3 - p2 - 1);
                string cDays = line.substr(p3 + 1, p4 - p3 - 1);

                cout << "Room No: " << rNo << " | Name: " << cName
                     << " | Phone: " << cPhone << " | Days: " << cDays << endl;
            }
        }
        if (!found) cout << "No records available." << endl;
        inFile.close();
    }

    void generateBill() {
        ifstream inFile("hotel_records.txt");
        if (!inFile) {
            cout << "\nNo booking records found!" << endl;
            return;
        }

        int searchRoom;
        cout << "\nEnter Room Number to Generate Bill: ";
        cin >> searchRoom;

        string line;
        bool found = false;
        while (getline(inFile, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|');
            int rNo = stoi(line.substr(0, p1));

            if (rNo == searchRoom) {
                found = true;
                size_t p2 = line.find('|', p1 + 1);
                size_t p3 = line.find('|', p2 + 1);
                size_t p4 = line.find('|', p3 + 1);

                string cName = line.substr(p1 + 1, p2 - p1 - 1);
                int cDays = stoi(line.substr(p3 + 1, p4 - p3 - 1));
                double rate = stod(line.substr(p4 + 1));
                double total = cDays * rate;

                cout << "\n===== HOTEL BILL SUMMARY =====" << endl;
                cout << "Room Number   : " << rNo << endl;
                cout << "Customer Name : " << cName << endl;
                cout << "Days Stayed   : " << cDays << endl;
                cout << "Rate per Day  : Rs. " << rate << endl;
                cout << "Total Amount  : Rs. " << total << endl;
                cout << "==============================" << endl;
                break;
            }
        }
        if (!found) cout << "Room number not found in records!" << endl;
        inFile.close();
    }
};

int main() {
    Hotel h;
    int choice;

    do {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Book Room" << endl;
        cout << "2. View Customer Details" << endl;
        cout << "3. Generate Bill" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1: h.bookRoom(); break;
            case 2: h.viewCustomerDetails(); break;
            case 3: h.generateBill(); break;
            case 4: cout << "Exiting System. Thank you!" << endl; break;
            default: cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 4);

    return 0;
}
