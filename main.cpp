#include <iostream>
#include <vector>
#include <string>


using namespace std;

/* =========================================================
   PRODUCT CLASS
   ========================================================= */
class Product {
private:
    int id;
    string name;
    double price;

public:
    Product(int i, string n, double p) {
        id = i;
        name = n;
        price = p;
    }

    int getId() const {
        return id;
    }
    string getName() const {
        return name;
    }
    double getPrice() const {
        return price;
    }

    void display() const {
        cout << " " << id << "\t\t" << name << "\t\t$" << price << endl;
    }
};

/* =========================================================
   SYSTEM USER (Base Class)
   ========================================================= */
class SystemUser {
protected:
    string username;
    string password;

public:
    SystemUser(string u, string p) {
        username = u;
        password = p;
    }

    bool authenticate(string u, string p) const {
        return (username == u && password == p);
    }

    virtual void menu() = 0;
};

/* =========================================================
   ADMIN CLASS
   ========================================================= */
class Admin : public SystemUser {
private:
    vector<Product>& products;

public:
    Admin(string u, string p, vector<Product>& pList) : SystemUser(u, p), products(pList) {}

    void viewProducts() const {
        cout << "\n================ CURRENT STOCK ================\n";
        cout << " ID\t\tNAME\t\tPRICE\n";
        cout << "-----------------------------------------------\n";
        for (Product p : products) {
            p.display();
        }
        cout << "-----------------------------------------------\n";
    }

    void addProduct() {
        int id; 
        string name;
        double price;
        cout << "\n[ ADD NEW PRODUCT ]\n";
        cout << "Enter Product ID: ";
        if (!(cin >> id)) {
            cin.clear();
            cout << "Invalid ID input. Aborting add.\n";
            return;
        }
        cout << "Enter Product Name: ";
        getline(cin>> ws, name);
        cout << "Enter Product Price: ";

        if (!(cin >> price)) {
            cin.clear();
            cout << "Invalid price input. Aborting add.\n";
            return;
        }

        products.push_back(Product(id, name, price));
        cout << "\nProduct successfully added to store!\n";
    }

    void menu() {
        int choice;
        do {
            cout << "\n>>>>>>>>>> ADMIN DASHBOARD <<<<<<<<<<\n";
            cout << " [1] View All Products\n";
            cout << " [2] Add New Product\n";
            cout << " [0] Logout\n";
            cout << "-------------------------------------\n";
            cout << "Enter Choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }

            switch (choice) {
            case 1: 
                viewProducts(); 
                break;
            case 2: 
                addProduct(); 
                break;
            case 0: 
                cout << "Logging out Admin...\n"; 
                break;
            default:
                cout << "Invalid Selection!\n";
            }
        } while (choice != 0);
    }
};

/* =========================================================
   CUSTOMER CLASS
   ========================================================= */
class Customer : public SystemUser {
private:
    vector<Product>& products;
    vector<Product> cart;

public:
    Customer(string u, string p, vector<Product>& pList) : SystemUser(u, p), products(pList) {}

    void viewProducts() const {
        cout << "\n================ STORE CATALOGUE ================\n";
        cout << " ID\t\tNAME\t\tPRICE\n";
        cout << "-------------------------------------------------\n";
        for (Product p : products)
            p.display();
    }

    void addToCart() {
        while (true) {
            int id;
            viewProducts();
            cout << "\nEnter Product ID to add or Enter 0 to exit: ";
            if (!(cin >> id)) {
                cin.clear();
                cout << "[✖] Invalid input.\n";
                return;
            }
   if (id == 0) 
                break;

            bool found = false;
            for (Product p : products) {
                if (p.getId() == id) {
                    cart.push_back(p);
                    cout << "[✔] " << p.getName() << " added to your cart!\n";
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "[✖] Error: Product ID not found!\n";
        }
    }

    void viewCart() const {
        double total = 0;
        cout << "\n================= YOUR CART =================\n";
        if (cart.empty()) {
            cout << " Cart is currently empty! \n";
        }
        else {
            for (Product p : cart) {
                p.display();
                total += p.getPrice();
            }
        }
        cout << "---------------------------------------------\n";
        cout << "TOTAL PAYABLE: $" << total << endl;
    }

    void menu() {
        int choice;
        do {
            cout << "\n>>>>>>>>>> CUSTOMER MENU <<<<<<<<<<\n";
            cout << " [1] View Products\n";
            cout << " [2] Add to Cart\n";
            cout << " [3] View My Cart\n";
            cout << " [0] Logout\n";
            cout << "-----------------------------------\n";
            cout << "Enter Choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }

            switch (choice) {
            case 1:
                viewProducts();
                break;
            case 2:
                addToCart();
                break;
            case 3:
                viewCart();
                break;
            case 0:
                cout << "Logging out Customer...\n";
                break;
            default:
                cout << "Invalid Selection!\n";
            }
        } while (choice != 0);
    }
};

/* =========================================================
   MAIN FUNCTION
   ========================================================= */
int main() {


    vector<Product> products = {
        Product(101, "Gaming Laptop", 1500.00),
        Product(102, "Wireless Mouse", 25.50),
        Product(103, "Mechanical Keyboard", 75.00)
    };

    Admin admin("admin", "123", products);
    Customer customer("user", "111", products);

    int role;
    while (true) {
        cout << "\n************************************";
        cout << "\n* WELCOME TO ONLINE-SHOPPING *";
        cout << "\n************************************";
        cout << "\n 1. Admin Access\n 2. Customer Access\n 0. Shutdown System\n";
        cout << "------------------------------------\n";
        cout << "Select Role: ";
        if (!(cin >> role)) {
            cin.clear();
            cout << "Invalid input. Please enter 0, 1 or 2.\n";
            continue;
        }

        if (role == 0) break;

        string u, p;
        cout << "Username: ";
        cin >> u;
        cout << "Password: ";
        cin >> p;

        switch (role) {
        case 1:
            if (admin.authenticate(u, p)) {
                admin.menu();
            }
            else {
                cout << "\n[!] Invalid Admin Credentials. Try Again.\n";
            }
            break;
        case 2:
            if (customer.authenticate(u, p)) {
                customer.menu();
            }
            else {
                cout << "\n[!] Invalid Customer Credentials. Try Again.\n";
            }
            break;
        default:
            cout << "\n[!] Invalid Role selection. Try Again.\n";
        }
    }

    cout << "\nSystem Shutdown. Goodbye!\n";
    return 0;
}
