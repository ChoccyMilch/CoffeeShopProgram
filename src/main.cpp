/*
Coffee shop ordering system for CSC-154 Final
*/

#include <iostream>

using namespace std;

void studentMenu() {
    cout << "\n[Student ordering is coming in the next version.]\n";
}

void baristaMenu() {
    cout << "\n[Barista order queue is coming in a future version.]\n";
}

void managerMenu() {
    cout << "\n[Manager menu editing is coming in a future version.]\n";
}

int main() {
    int choice = 0;

    cout << "=====================================\n";
    cout << "  Welcome to the Campus Coffee Shop\n";
    cout << "=====================================\n";
    // Menu optons.
    do {
        cout << "\nWho are you?\n";
        cout << "1. Student  (place an order)\n";
        cout << "2. Barista  (view the order queue)\n";
        cout << "3. Manager  (update the menu)\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        // Get choice and validate input.
        switch (choice) {
            case 1: studentMenu(); break;
            case 2: baristaMenu(); break;
            case 3: managerMenu(); break;
            case 4: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice. Please pick 1-4.\n";
        }
    } while (choice != 4);

    return 0;
}
