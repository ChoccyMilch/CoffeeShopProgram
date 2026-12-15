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

const double MAX_PRICE = 50.00;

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
    deque<Order> queue;     // Orders waiting to be made (From oldest to newest).
    int nextOrderId = 1;
    int completedCount = 0;
};

// Formats a number with money symbol, example: "$3.50".
string money(double amount) {
    ostringstream out;
    out << "$" << fixed << setprecision(2) << amount;
    return out.str();
}

// ---------------- Input Helpers ----------------

// Reads one full line. If input is closed (Ctrl+D / Ctrl+Z), exit cleanly instead of looping forever.
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput closed. Goodbye!\n";
        exit(0);
    }
    return line;
}

// Sanitizes spaces/tabs from the start and end of a string.
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

string toLower(string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// Keeps asking until the user types a whole number from min to max. Rejects letters ("abc"), mixed input ("2abc"), decimals ("2.5"), and blanks.
int readInt(const string& prompt, int min, int max) {
    while (true) {
        stringstream ss(trim(readLine(prompt)));
        int value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= min && value <= max) {
            return value;
        }
        cout << "Invalid input. Please enter a number from " << min
             << " to " << max << ".\n";
    }
}

// Keeps asking until the user types a price greater than 0 and up to MAX_PRICE.
double readPrice(const string& prompt) {
    while (true) {
        stringstream ss(trim(readLine(prompt)));
        double value;
        char extra;
        if (ss >> value && !(ss >> extra) && value > 0 && value <= MAX_PRICE) {
            return value;
        }
        cout << "Invalid price. Enter an amount greater than $0.00 and up to "
             << money(MAX_PRICE) << " (example: 3.50).\n";
    }
}

// Keeps asking until the user types something that is not blank.
string readText(const string& prompt) {
    while (true) {
        string text = trim(readLine(prompt));
        if (!text.empty()) return text;
        cout << "This field cannot be blank.\n";
    }
}

// ---------------- Display Helpers ----------------

void showMenu(const CoffeeShop& shop) {
    cout << "\n------------ MENU ------------\n";
    if (shop.menu.empty()) {
        cout << "(The menu is empty.)\n";
        return;
    }
    for (size_t i = 0; i < shop.menu.size(); i++) {
        cout << i + 1 << ". " << left << setw(20) << shop.menu[i].name
             << money(shop.menu[i].price) << "\n";
    }
}

// ---------------- Student Menu ----------------

void studentMenu(CoffeeShop& shop) {
    if (shop.menu.empty()) {
        cout << "\nSorry, nothing is available to order right now.\n";
        return;
    }
    showMenu(shop);

    int choice = readInt("Enter item number to order (0 to cancel): ",
                         0, (int)shop.menu.size());
    if (choice == 0) {
        cout << "Order cancelled.\n";
        return;
    }

    string name = readText("Enter your name for the order: ");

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

    int id = readInt("Enter order # to mark as done (0 to cancel): ",
                     0, shop.nextOrderId - 1);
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
    cout << "Order #" << id << " is not in the queue (it may already be done).\n";
}

void baristaMenu(CoffeeShop& shop) {
    while (true) {
        cout << "\n=== BARISTA ===  (" << shop.queue.size() << " waiting, "
             << shop.completedCount << " completed)\n";
        cout << "1. View order queue\n";
        cout << "2. Mark an order as done\n";
        cout << "3. Back to main menu\n";

        int choice = readInt("Enter choice: ", 1, 3);
        if (choice == 1) showQueue(shop);
        else if (choice == 2) markOrderDone(shop);
        else return;
    }
}

// ---------------- Manager Menu ----------------

void addMenuItem(CoffeeShop& shop) {
    string name = readText("New item name: ");

    for (const MenuItem& item : shop.menu) {
        if (toLower(item.name) == toLower(name)) {
            cout << "\"" << item.name << "\" is already on the menu. Item not added.\n";
            return;
        }
    }

    double price = readPrice("Price: $");
    shop.menu.push_back({name, price});
    cout << name << " added to the menu at " << money(price) << ".\n";
}

void changePrice(CoffeeShop& shop) {
    showMenu(shop);
    if (shop.menu.empty()) return;

    int choice = readInt("Item number to change (0 to cancel): ",
                         0, (int)shop.menu.size());
    if (choice == 0) return;

    MenuItem& item = shop.menu[choice - 1];
    double price = readPrice("New price for " + item.name + ": $");
    item.price = price;
    cout << item.name << " is now " << money(price) << ".\n";
}

void removeMenuItem(CoffeeShop& shop) {
    showMenu(shop);
    if (shop.menu.empty()) return;

    int choice = readInt("Item number to remove (0 to cancel): ",
                         0, (int)shop.menu.size());
    if (choice == 0) return;

    // Orders already in the queue keep their own copy of the item name/price, so removing an item does not affect drinks that were already ordered.
    cout << shop.menu[choice - 1].name << " removed from the menu.\n";
    shop.menu.erase(shop.menu.begin() + (choice - 1));
}

void managerMenu(CoffeeShop& shop) {
    int choice = 0;
    do {
        cout << "\n=== MANAGER ===\n";
        cout << "1. View menu\n";
        cout << "2. Add a menu item\n";
        cout << "3. Change an item's price\n";
        cout << "4. Remove a menu item\n";
        cout << "5. Back to main menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: showMenu(shop); break;
            case 2: addMenuItem(shop); break;
            case 3: changePrice(shop); break;
            case 4: removeMenuItem(shop); break;
            case 5: break;
            default: cout << "Invalid choice. Please pick 1-5.\n";
        }
    } while (choice != 5);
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

    cout << "=====================================\n";
    cout << "  Welcome to the Campus Coffee Shop\n";
    cout << "=====================================\n";

    while (true) {
        cout << "\nWho are you?\n";
        cout << "1. Student  (place an order)\n";
        cout << "2. Barista  (view the order queue)\n";
        cout << "3. Manager  (update the menu)\n";
        cout << "4. Exit\n";

        int choice = readInt("Enter choice: ", 1, 4);
        switch (choice) {
            case 1: studentMenu(shop); break;
            case 2: baristaMenu(shop); break;
            case 3: managerMenu(shop); break;
            case 4:
                cout << "\nGoodbye!\n";
                return 0;
        }
    }
}