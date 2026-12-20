#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <stack>
#include <utility>

using namespace std;

const string FILE_NAME = "contacts.txt";

map<string, string> contacts;              
stack<pair<string, string>> deletedStack; 


void loadContacts() {
    ifstream file(FILE_NAME);
    string line;
    while (getline(file, line)) {
        int comma = line.find(',');
        if (comma == -1) continue;
        string name = line.substr(0, comma);
        string phone = line.substr(comma + 1);
        contacts[name] = phone;
    }
    cout << "Loaded " << contacts.size() << " contact(s) from " << FILE_NAME << "\n";
}


void saveContacts() {
    ofstream file(FILE_NAME);
    for (auto& c : contacts)
        file << c.first << "," << c.second << "\n";
    cout << "Saved " << contacts.size() << " contact(s) to " << FILE_NAME << "\n";
}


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

void editContact() {
    string name, phone;
    cout << "Name of contact to edit: ";
    getline(cin, name);
    if (!contacts.count(name)) {
        cout << "Contact not found.\n";
        return;
    }
    cout << "New phone: ";
    getline(cin, phone);
    contacts[name] = phone;
    cout << "Contact updated.\n";
}

void deleteContact() {
    string name;
    cout << "Name of contact to delete: ";
    getline(cin, name);
    if (!contacts.count(name)) {
        cout << "Contact not found.\n";
        return;
    }
    deletedStack.push({name, contacts[name]}); 
    contacts.erase(name);
    cout << "Contact deleted.\n";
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

void searchContact() {
    string name;
    cout << "Name to search: ";
    getline(cin, name);
    auto it = contacts.find(name);  
    if (it == contacts.end())
        cout << "Contact not found.\n";
    else
        cout << it->first << " : " << it->second << "\n";
}

void undoDelete() {
    if (deletedStack.empty()) {
        cout << "Nothing to undo.\n";
        return;
    }
    pair<string, string> last = deletedStack.top();  
    deletedStack.pop();
    contacts[last.first] = last.second;
    cout << "Restored: " << last.first << "\n";
}


int main() {
    loadContacts();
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
        else if (choice == "2") editContact();
        else if (choice == "3") deleteContact();
        else if (choice == "4") printContacts();
        else if (choice == "5") searchContact();
        else if (choice == "6") undoDelete();
        else if (choice == "7") {
            saveContacts();
            cout << "Goodbye!\n";
            break;
        }
        else cout << "Invalid choice.\n";
    }
    return 0;
}
