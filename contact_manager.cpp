
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cctype>
using namespace std;

// Contact structure
struct Contact {
    string name;
    string phone;
    string email;
};

// Remove extra spaces from beginning and end
string trim(string str) {
    size_t start = str.find_first_not_of(" \t\r\n");

    if (start == string::npos)
        return "";

    size_t end = str.find_last_not_of(" \t\r\n");

    return str.substr(start, end - start + 1);
}

// Convert text to lowercase
string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });

    return str;
}

// Check whether phone contains exactly 10 digits
bool validPhone(string phone) {
    if (phone.length() != 10)
        return false;

    for (char c : phone) {
        if (!isdigit(static_cast<unsigned char>(c)))
            return false;
    }

    return true;
}

// Check whether a field contains the file separator
bool validField(string str) {
    return str.find('|') == string::npos &&
           str.find('\n') == string::npos &&
           str.find('\r') == string::npos;
}

// Save contacts into file
void saveContacts(vector<Contact>& contacts) {
    ofstream file("contacts.txt");

    if (!file) {
        cout << "Error: Unable to save contacts!" << endl;
        return;
    }

    for (const Contact& c : contacts) {
        file << c.name << "|"
             << c.phone << "|"
             << c.email << endl;
    }

    file.close();
}

// Load contacts from file
void loadContacts(vector<Contact>& contacts) {
    ifstream file("contacts.txt");

    if (!file)
        return;

    string line;

    while (getline(file, line)) {
        size_t first = line.find('|');
        size_t second = line.find('|', first == string::npos
                                      ? 0 : first + 1);

        if (first == string::npos ||
            second == string::npos)
            continue;

        Contact c;

        c.name = line.substr(0, first);
        c.phone = line.substr(first + 1,
                              second - first - 1);
        c.email = line.substr(second + 1);

        if (c.name.empty() || !validPhone(c.phone))
            continue;

        bool duplicate = false;

        for (const Contact& existing : contacts) {
            if (existing.phone == c.phone) {
                duplicate = true;
                break;
            }
        }

        if (!duplicate)
            contacts.push_back(c);
    }

    file.close();
}

// Display contacts in alphabetical order
void viewContacts(vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "\nNo contacts available." << endl;
        return;
    }

    vector<Contact> sortedContacts = contacts;

    sort(sortedContacts.begin(), sortedContacts.end(),
        [](const Contact& a, const Contact& b) {
            return toLowerCase(a.name) <
                   toLowerCase(b.name);
        });

    cout << "\n================ CONTACT LIST ================\n";

    cout << left
         << setw(22) << "NAME"
         << setw(15) << "PHONE"
         << "EMAIL" << endl;

    cout << string(65, '-') << endl;

    for (const Contact& c : sortedContacts) {
        cout << left
             << setw(22) << c.name
             << setw(15) << c.phone
             << c.email << endl;
    }

    cout << string(65, '-') << endl;
}

// Add a new contact
void addContact(vector<Contact>& contacts) {
    Contact c;

    cout << "\nEnter Name: ";
    getline(cin, c.name);
    c.name = trim(c.name);

    if (c.name.empty()) {
        cout << "Name cannot be empty!" << endl;
        return;
    }

    cout << "Enter Phone Number: ";
    getline(cin, c.phone);
    c.phone = trim(c.phone);

    if (!validPhone(c.phone)) {
        cout << "Invalid phone number! Enter exactly 10 digits."
             << endl;
        return;
    }

    // Check duplicate phone number
    for (const Contact& existing : contacts) {
        if (existing.phone == c.phone) {
            cout << "This phone number already exists!" << endl;
            return;
        }
    }

    cout << "Enter Email: ";
    getline(cin, c.email);
    c.email = trim(c.email);

    if (!validField(c.name) || !validField(c.email)) {
        cout << "The name and email cannot contain the | symbol."
             << endl;
        return;
    }

    contacts.push_back(c);
    saveContacts(contacts);

    cout << "\nContact added successfully!" << endl;
}

// Search contacts by partial name or phone
vector<int> searchContacts(vector<Contact>& contacts) {
    string keyword;

    cout << "\nEnter Name or Phone Number to Search: ";
    getline(cin, keyword);

    keyword = toLowerCase(trim(keyword));

    vector<int> results;

    if (keyword.empty()) {
        cout << "Search text cannot be empty!" << endl;
        return results;
    }

    for (int i = 0; i < (int)contacts.size(); i++) {
        string name = toLowerCase(contacts[i].name);
        string phone = contacts[i].phone;

        if (name.find(keyword) != string::npos ||
            phone.find(keyword) != string::npos) {
            results.push_back(i);
        }
    }

    return results;
}

// Display search results
void searchContact(vector<Contact>& contacts) {
    vector<int> results = searchContacts(contacts);

    if (results.empty()) {
        cout << "\nNo matching contacts found." << endl;
        return;
    }

    cout << "\nSearch Results:\n";

    for (int i : results) {
        cout << "\nName: " << contacts[i].name;
        cout << "\nPhone: " << contacts[i].phone;
        cout << "\nEmail: " << contacts[i].email;
        cout << "\n----------------------";
    }

    cout << endl;
}

// Delete a contact after confirmation
void deleteContact(vector<Contact>& contacts) {
    vector<int> results = searchContacts(contacts);

    if (results.empty()) {
        cout << "\nNo matching contacts found." << endl;
        return;
    }

    cout << "\nMatching Contacts:\n";

    for (int i = 0; i < (int)results.size(); i++) {
        int index = results[i];

        cout << i + 1 << ". "
             << contacts[index].name
             << " | " << contacts[index].phone
             << " | " << contacts[index].email << endl;
    }

    int choice;

    cout << "\nEnter the contact number to delete: ";

    if (!(cin >> choice)) {
        cout << "Invalid input!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore(10000, '\n');

    if (choice < 1 || choice > (int)results.size()) {
        cout << "Invalid selection!" << endl;
        return;
    }

    int index = results[choice - 1];

    cout << "\nContact selected: "
         << contacts[index].name << endl;

    char confirm;

    cout << "Are you sure you want to delete this contact? (y/n): ";
    cin >> confirm;
    cin.ignore(10000, '\n');

    if (confirm == 'y' || confirm == 'Y') {
        contacts.erase(contacts.begin() + index);
        saveContacts(contacts);

        cout << "Contact deleted successfully!" << endl;
    }
    else {
        cout << "Deletion cancelled. Contact was not removed."
             << endl;
    }
}

int main() {
    vector<Contact> contacts;
    int choice;

    // Load saved contacts when program starts
    loadContacts(contacts);

    cout << "Welcome to Contact Management System!" << endl;
    cout << "Loaded " << contacts.size()
         << " saved contacts." << endl;

    do {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Contact";
        cout << "\n2. View All Contacts";
        cout << "\n3. Search Contact";
        cout << "\n4. Delete Contact";
        cout << "\n5. Exit";
        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                addContact(contacts);
                break;

            case 2:
                viewContacts(contacts);
                break;

            case 3:
                searchContact(contacts);
                break;

            case 4:
                deleteContact(contacts);
                break;

            case 5:
                cout << "\nThank you for using Contact Manager!"
                     << endl;
                break;

            default:
                cout << "Invalid choice! Please try again."
                     << endl;
        }

    } while (choice != 5);

    return 0;
}
