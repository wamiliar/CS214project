#include <iostream>
#include <string>

using namespace std;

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

        if (choice == "7") {
            cout << "Goodbye!\n";
            break;
        }
        else if (choice >= "1" && choice <= "6" && choice.size() == 1)
            cout << "Coming soon.\n";
        else
            cout << "Invalid choice.\n";
    }
    return 0;
}
