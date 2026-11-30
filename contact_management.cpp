#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void addContact() {
    ofstream outFile("contacts.txt", ios::app);
    string name, phone, email;

    cin.ignore();
    cout << "\n--- Add New Contact ---" << endl;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Phone Number: ";
    getline(cin, phone);
    cout << "Enter Email: ";
    getline(cin, email);

    outFile << name << "|" << phone << "|" << email << endl;
    outFile.close();
    cout << "Contact saved successfully!" << endl;
}

void viewContacts() {
    ifstream inFile("contacts.txt");
    if (!inFile) {
        cout << "\nNo contacts found!" << endl;
        return;
    }

    string line;
    int count = 0;
    cout << "\n===== ALL CONTACTS =====" << endl;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        count++;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);

        string name = line.substr(0, p1);
        string phone = line.substr(p1 + 1, p2 - p1 - 1);
        string email = line.substr(p2 + 1);

        cout << count << ". Name: " << name
             << " | Phone: " << phone
             << " | Email: " << email << endl;
    }
    if (count == 0) cout << "Contact list is empty." << endl;
    inFile.close();
}

void searchContact() {
    ifstream inFile("contacts.txt");
    if (!inFile) {
        cout << "\nNo contacts found!" << endl;
        return;
    }

    string searchName, line;
    cin.ignore();
    cout << "\nEnter Name to Search: ";
    getline(cin, searchName);

    bool found = false;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);

        string name = line.substr(0, p1);
        string phone = line.substr(p1 + 1, p2 - p1 - 1);
        string email = line.substr(p2 + 1);

        if (name.find(searchName) != string::npos) {
            found = true;
            cout << "Found -> Name: " << name
                 << " | Phone: " << phone
                 << " | Email: " << email << endl;
        }
    }
    if (!found) cout << "No matching contact found!" << endl;
    inFile.close();
}

void deleteContact() {
    ifstream inFile("contacts.txt");
    if (!inFile) {
        cout << "\nNo contacts found!" << endl;
        return;
    }

    string delName, line;
    cin.ignore();
    cout << "\nEnter Exact Name to Delete: ";
    getline(cin, delName);

    ofstream tempFile("temp.txt");
    bool deleted = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        string name = line.substr(0, p1);

        if (name == delName && !deleted) {
            deleted = true;
            continue;
        }
        tempFile << line << endl;
    }

    inFile.close();
    tempFile.close();

    remove("contacts.txt");
    rename("temp.txt", "contacts.txt");

    if (deleted)
        cout << "Contact deleted successfully!" << endl;
    else
        cout << "Contact not found!" << endl;
}

int main() {
    int choice;

    do {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add Contact" << endl;
        cout << "2. View All Contacts" << endl;
        cout << "3. Search Contact" << endl;
        cout << "4. Delete Contact" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        switch (choice) {
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5: cout << "Exiting Contact Management System. Thank you!" << endl; break;
            default: cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 5);

    return 0;
}
