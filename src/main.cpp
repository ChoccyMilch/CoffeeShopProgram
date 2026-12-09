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
    int completedCount = 0;
};

// Formats a number as money, example: "$3.50".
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

// ---------------- Student Menu ----------------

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

    size_t ahead = shop.queue.size();
    const MenuItem& item = shop.menu[choice - 1];
    Order order = {shop.nextOrderId++, name, item.name, item.price};
    shop.queue.push_back(order);

    cout << "\nSuccess! Order #" << order.id << " placed for " << order.customer
         << ": " << order.item << " (" << money(order.price) << ").\n";
    cout << "Orders ahead of you: " << ahead << "\n";
}

// ---------------- Barista ----------------

void showQueue(const CoffeeShop& shop) {
    cout << "\n--------- ORDER QUEUE ---------\n";
    if (shop.queue.empty()) {
        cout << "No orders in the queue.\n";
        return;
    }
    for (const Order& o : shop.queue) {
        cout << "#" << left << setw(4) << o.id << setw(18) << o.item
             << "for " << o.customer << "\n";
    }
}

void markOrderDone(CoffeeShop& shop) {
    if (shop.queue.empty()) {
        cout << "\nNo orders in the queue to mark as done.\n";
        return;
    }
    showQueue(shop);

    int id;
    cout << "Enter order # to mark as done (0 to cancel): ";
    cin >> id;
    if (id == 0) {
        cout << "Cancelled.\n";
        return;
    }

    for (auto it = shop.queue.begin(); it != shop.queue.end(); ++it) {
        if (it->id == id) {
            cout << "Order #" << id << " (" << it->item << " for " << it->customer
                 << ") is DONE. Call out the name!\n";
            shop.queue.erase(it);
            shop.completedCount++;
            return;
        }
    }
    cout << "Order #" << id << " is not in the queue.\n";
}

void baristaMenu(CoffeeShop& shop) {
    int choice = 0;
    do {
        cout << "\n=== BARISTA ===  (" << shop.queue.size() << " waiting, "
             << shop.completedCount << " completed)\n";
        cout << "1. View order queue\n";
        cout << "2. Mark an order as done\n";
        cout << "3. Back to main menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: showQueue(shop); break;
            case 2: markOrderDone(shop); break;
            case 3: break;
            default: cout << "Invalid choice. Please pick 1-3.\n";
        }
    } while (choice != 3);
}

// ---------------- Manager Menu ----------------

void managerMenu() {
    cout << "\n[Manager menu editing is coming in the next version.]\n";
}

// ---------------- Main Menu ----------------

int main() {
    CoffeeShop shop;
    shop.menu = {
        {"Drip Coffee",   2.25},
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
            case 2: baristaMenu(shop); break;
            case 3: managerMenu(); break;
            case 4: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice. Please pick 1-4.\n";
        }
    } while (choice != 4);

    return 0;
}
