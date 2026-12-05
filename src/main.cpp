/*
Coffee shop ordering system for CSC-154 Final

Known issues:
- typing a letter instead of a number will cause the program to loop and crash.
*/

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <deque>

using namespace std;

struct MenuItem {
    string name;
    double price;
};

struct Order {
    int id;
    string customer;
    string item;
    double price;
};

struct CoffeeShop {
    vector<MenuItem> menu;
    deque<Order> queue;     // Orders waiting to be made (From oldest to newest)
    int nextOrderId = 1;
};

// Formats a number as money, e.g. 3.5 -> "$3.50"
string money(double amount) {
    ostringstream out;
    out << "$" << fixed << setprecision(2) << amount;
    return out.str();
}

void showMenu(const CoffeeShop& shop) {
    cout << "\n------------ MENU ------------\n";
    for (size_t i = 0; i < shop.menu.size(); i++) {
        cout << i + 1 << ". " << left << setw(20) << shop.menu[i].name
             << money(shop.menu[i].price) << "\n";
    }
}

void studentMenu(CoffeeShop& shop) {
    showMenu(shop);

    int choice;
    cout << "Enter item number to order (0 to cancel): ";
    cin >> choice;

    if (choice == 0) {
        cout << "Order cancelled.\n";
        return;
    }
    if (choice < 1 || choice > (int)shop.menu.size()) {
        cout << "That item is not on the menu.\n";
        return;
    }

    string name;
    cout << "Enter your name for the order: ";
    getline(cin >> ws, name);

    const MenuItem& item = shop.menu[choice - 1];
    Order order = {shop.nextOrderId++, name, item.name, item.price};
    shop.queue.push_back(order);

    cout << "\nSuccess! Order #" << order.id << " placed for " << order.customer
         << ": " << order.item << " (" << money(order.price) << ").\n";
}

void baristaMenu() {
    cout << "\n[Barista order queue is coming in the next version.]\n";
}

void managerMenu() {
    cout << "\n[Manager menu editing is coming in a future version.]\n";
}

int main() {
    CoffeeShop shop;
    shop.menu = {
        {"Cold Brew Coffee",   2.25},
        {"Latte",         3.75},
        {"Cappuccino",    3.50},
        {"Iced Coffee",   3.00},
        {"Hot Chocolate", 2.75}
    };

    int choice = 0;

    cout << "=====================================\n";
    cout << "  Welcome to the Campus Coffee Shop\n";
    cout << "=====================================\n";

    do {
        cout << "\nWho are you?\n";
        cout << "1. Student  (place an order)\n";
        cout << "2. Barista  (view the order queue)\n";
        cout << "3. Manager  (update the menu)\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: studentMenu(shop); break;
            case 2: baristaMenu(); break;
            case 3: managerMenu(); break;
            case 4: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice. Please pick 1-4.\n";
        }
    } while (choice != 4);

    return 0;
}