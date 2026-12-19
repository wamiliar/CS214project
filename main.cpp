#include <iostream>
#include <string>
#include <map>

using namespace std;

map<string, string> contacts; 

void addContact() {
    string name, phone;
    cout << "Name: ";
    getline(cin, name);
    if (contacts.count(name)) {
        cout << "This contact already exists.\n";
        return;
    }
    cout << "Phone: ";
    getline(cin, phone);
    contacts[name] = phone;
    cout << "Contact added.\n";
}

void printContacts() {
    if (contacts.empty()) {
        cout << "No contacts.\n";
        return;
    }
    cout << "--- Contacts (A to Z) ---\n";
    for (auto& c : contacts)         
        cout << c.first << " : " << c.second << "\n";
}

int main() {
    string choice;
    while (true) {
        cout << "\n===== Phone Contacts Book =====\n"
             << "1. Add contact\n"
             << "2. Edit contact\n"
             << "3. Delete contact\n"
             << "4. Print all contacts\n"
             << "5. Search contact\n"
             << "6. Undo last delete\n"
             << "7. Save and exit\n"
             << "Choose: ";
        if (!getline(cin, choice)) break;

        if (choice == "1") addContact();
        else if (choice == "4") printContacts();
        else if (choice == "7") {
            cout << "Goodbye!\n";
            break;
        }
        else if (choice == "2" || choice == "3" || choice == "5" || choice == "6")
            cout << "Coming soon.\n";
        else cout << "Invalid choice.\n";
    }
    return 0;
}
