#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <limits>

using namespace std;

struct MenuItem {
    string name;
    double price;
};

struct Order {
    int number;
    vector<MenuItem> items;
    string status;
    double total() const {
        double sum = 0.0;
        for (const MenuItem& item : items) sum += item.price;
        return sum;
    }
};

class CoffeeShop {
private:
    vector<MenuItem> menu;
    vector<Order> orders;
    int nextOrderNumber;

    // Reads a whole line and converts it to an integer safely.
    bool readInteger(const string& prompt, int& value) {
    cout << prompt;

    string line;
    if (!getline(cin, line)) {
        return false;
    }

    stringstream input(line);
    char extra;

    if (!(input >> value) || (input >> extra)) {
        cout << "Invalid input. Please enter a valid whole number.\n";
        return false;
    }

    return true;
}

    bool readPrice(const string& prompt, double& value) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream input(line);
        char extra;
        if (!(input >> value) || (input >> extra) || value <= 0.0) {
            cout << "Invalid price. Enter a number greater than zero.\\n";
            return false;
        }
        return true;
    }

public:
    CoffeeShop() : nextOrderNumber(1) {
        menu.push_back({"Coffee", 2.50});
        menu.push_back({"Latte", 3.75});
        menu.push_back({"Tea", 2.25});
        menu.push_back({"Hot Chocolate", 3.00});
    }

    void showMenu() const {
        cout << "\\n--- COFFEE SHOP MENU ---\\n";
        if (menu.empty()) {
            cout << "The menu is currently empty.\\n";
            return;
        }
        for (size_t i = 0; i < menu.size(); ++i) {
            cout << i + 1 << ". " << menu[i].name << " - $"
                 << fixed << setprecision(2) << menu[i].price << "\\n";
        }
    }

    void placeOrder() {
    if (menu.empty()) {
        cout << "Sorry, there are no menu items available.\n";
        return;
    }

    vector<MenuItem> selected;
    int choice;

    while (true) {
        showMenu();

        if (!readInteger("Enter a drink number (0 to finish): ", choice)) {
            continue;
        }

        if (choice == 0) {
            if (selected.empty()) {
                cout << "Order cancelled. No drinks were selected.\n";
                return;
            }
            break;
        }

        if (choice < 1 || choice > static_cast<int>(menu.size())) {
            cout << "Invalid drink selection. Please try again.\n";
            continue;
        }

        selected.push_back(menu[choice - 1]);

        cout << menu[choice - 1].name << " added to your order!\n";

        int continueChoice;

        while (true) {
            cout << "\nWould you like to order another drink?\n";
            cout << "1. Yes, continue ordering\n";
            cout << "2. No, finish my order\n";

            if (!readInteger("Choose an option: ", continueChoice)) {
                continue;
            }

            if (continueChoice == 1 || continueChoice == 2) {
                break;
            }

            cout << "Invalid choice. Enter 1 or 2.\n";
        }

        if (continueChoice == 2) {
            break;
        }
    }

    Order order{nextOrderNumber, selected, "Pending"};
    orders.push_back(order);

    cout << "\nYour order has been placed!\n";
    cout << "Order #" << nextOrderNumber << " submitted successfully!\n";
    cout << "Order total: $" << fixed << setprecision(2)
         << order.total() << "\n";
    cout << "Your order is now in the barista queue.\n";

    ++nextOrderNumber;
}

    void viewOrders() const {
        cout << "\\n--- BARISTA ORDER QUEUE ---\\n";
        if (orders.empty()) {
            cout << "There are no orders yet.\\n";
            return;
        }
        for (const Order& order : orders) {
            cout << "Order #" << order.number << " | ";
            for (size_t i = 0; i < order.items.size(); ++i) {
                cout << order.items[i].name;
                if (i + 1 < order.items.size()) cout << ", ";
            }
            cout << " | $" << fixed << setprecision(2) << order.total()
                 << " | " << order.status << "\\n";
        }
    }

    void completeOrder() {
        bool pendingExists = false;
        for (const Order& order : orders)
            if (order.status == "Pending") pendingExists = true;

        if (!pendingExists) {
            cout << "There are no pending orders to complete.\\n";
            return;
        }

        viewOrders();
        int number;
        if (!readInteger("Enter the order number to mark completed: ", number)) return;

        for (Order& order : orders) {
            if (order.number == number) {
                if (order.status == "Completed")
                    cout << "That order is already completed.\\n";
                else {
                    order.status = "Completed";
                    cout << "Order #" << number << " marked as Completed.\\n";
                }
                return;
            }
        }
        cout << "Order number not found.\\n";
    }

    void addMenuItem() {
        cout << "Enter the new item name: ";
        string name;
        getline(cin, name);
        if (name.empty()) {
            cout << "Item name cannot be blank.\\n";
            return;
        }
        double price;
        if (!readPrice("Enter the item price: $", price)) return;
        menu.push_back({name, price});
        cout << name << " added to the menu.\\n";
    }

    void editMenuItem() {
        if (menu.empty()) {
            cout << "There are no menu items to edit.\\n";
            return;
        }
        showMenu();
        int choice;
        if (!readInteger("Enter the menu item number to edit: ", choice)) return;
        if (choice < 1 || choice > static_cast<int>(menu.size())) {
            cout << "Invalid menu item number.\\n";
            return;
        }

        MenuItem& item = menu[choice - 1];
        cout << "New name (press Enter to keep '" << item.name << "'): ";
        string name;
        getline(cin, name);

        cout << "New price (press Enter to keep current price): ";
        string priceLine;
        getline(cin, priceLine);
        if (!priceLine.empty()) {
            stringstream input(priceLine);
            double price;
            char extra;
            if (!(input >> price) || (input >> extra) || price <= 0.0) {
                cout << "Invalid price. No changes were made.\\n";
                return;
            }
            item.price = price;
        }
        if (!name.empty()) item.name = name;
        cout << "Menu item updated.\\n";
    }

    void removeMenuItem() {
        if (menu.empty()) {
            cout << "There are no menu items to remove.\\n";
            return;
        }
        showMenu();
        int choice;
        if (!readInteger("Enter the menu item number to remove: ", choice)) return;
        if (choice < 1 || choice > static_cast<int>(menu.size())) {
            cout << "Invalid menu item number.\\n";
            return;
        }
        string removed = menu[choice - 1].name;
        menu.erase(menu.begin() + (choice - 1));
        cout << removed << " removed from the menu.\\n";
    }

    void customerMenu() {
        cout << "\nWelcome to the Campus Coffee Shop!\n";
        cout << "You can browse our menu or place an order below.\n";
        
        while (true) {
            cout << "\n--- CUSTOMER MENU ---\n";
            cout << "1. View available drinks and prices\n";
            cout << "2. Place a coffee shop order\n";
            cout << "0. Return to main menu\n";
            
            int choice;
            if (!readInteger("Choose an option: ", choice)) continue;
            
            if (choice == 1) {
                showMenu();
            }
            else if (choice == 2) {
                placeOrder();
            }
            else if (choice == 0) {
                cout << "Returning to the main menu...\n";
                return;
            }
            else {
                cout << "Invalid choice. Enter 1, 2, or 0.\\n";
            }
        }
    }

    void baristaMenu() {
        cout << "\nWelcome to the Barista Order Station!\n";
        cout << "Here you can manage incoming customer orders.\n";
        
        while (true) {
            cout << "\n--- BARISTA MENU ---\n";
            cout << "1. View pending and completed orders\n";
            cout << "2. Mark an order as completed\n";
            cout << "0. Return to main menu\n";
            
            int choice;
            if (!readInteger("Choose an option: ", choice)) continue;
            
            if (choice == 1) {
                viewOrders();
            }
            else if (choice == 2) {
                completeOrder();
            }
            else if (choice == 0) {
                cout << "Returning to the main menu...\n";
                return;
            }
            else {
                cout << "Invalid choice. Enter 1, 2, or 0.\n";
            }
        }
    }

    void managerMenu() {
    cout << "\nWelcome to the Manager Control Panel!\n";
    cout << "Here you can manage the coffee shop menu.\n";

    while (true) {
        cout << "\n--- MANAGER MENU ---\n";
        cout << "1. View current menu\n";
        cout << "2. Add a new menu item\n";
        cout << "3. Edit an existing menu item\n";
        cout << "4. Remove a menu item\n";
        cout << "0. Return to main menu\n";

        int choice;
        if (!readInteger("Choose an option: ", choice)) continue;

        if (choice == 1) {
            showMenu();
        }
        else if (choice == 2) {
            addMenuItem();
        }
        else if (choice == 3) {
            editMenuItem();
        }
        else if (choice == 4) {
            removeMenuItem();
        }
        else if (choice == 0) {
            cout << "Returning to the main menu...\n";
            return;
        }
        else {
            cout << "Invalid choice. Please enter 1, 2, 3, 4, or 0.\n";
        }
    }
}

    void run() {
        cout << "Welcome to the Campus Coffee Shop Ordering System!\\n";
        while (true) {
            cout << "\\n========== MAIN MENU ==========\\n"
                 << "1. Customer\\n2. Barista\\n3. Manager\\n0. Exit\\n";
            int choice;
            if (!readInteger("Select your role: ", choice)) continue;
            if (choice == 1) customerMenu();
            else if (choice == 2) baristaMenu();
            else if (choice == 3) managerMenu();
            else if (choice == 0) {
                cout << "Thank you for using the system. Goodbye!\\n";
                break;
            } else cout << "Invalid choice. Enter 1, 2, 3, or 0.\\n";
        }
    }
};

int main() {
    CoffeeShop shop;
    shop.run();
    return 0;
}
