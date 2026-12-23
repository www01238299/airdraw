#include <iostream>
#include <string>
#include <vector>

using namespace std;

// --- Base Class ---
class Product {
protected:
    int id;
    string name;
    double price;

public:
    // Constructor
    Product(int i = 0, string n = "", double p = 0.0) {
        id = i;
        name = n;
        price = p;
    }

    // Virtual function for Polymorphism
    virtual void displayDetails() {
        cout << "\nProduct ID: " << id;
        cout << "\nName: " << name;
        cout << "\nBase Price: " << price;
    }

    // Pure virtual function
    virtual double calculateFinalPrice() = 0; 
};

// --- Virtual Inheritance to demonstrate Virtual Classes ---
class TaxableItem : virtual public Product {
protected:
    double taxPercentage;
public:
    TaxableItem(int i, string n, double p, double t) : Product(i, n, p) {
        taxPercentage = t;
    }
};

class DiscountedItem : virtual public Product {
protected:
    double discountPercentage;
public:
    DiscountedItem(int i, string n, double p, double d) : Product(i, n, p) {
        discountPercentage = d;
    }
};

// --- Derived Class (Multiple Inheritance with Virtual Base Class) ---
class SupermarketItem : public TaxableItem, public DiscountedItem {
public:
    SupermarketItem(int i, string n, double p, double t, double d) 
        : Product(i, n, p), TaxableItem(i, n, p, t), DiscountedItem(i, n, p, d) {}

    // Overriding the virtual function (Polymorphism)
    double calculateFinalPrice() {
        double taxAmount = price * (taxPercentage / 100);
        double discountAmount = price * (discountPercentage / 100);
        return price + taxAmount - discountAmount;
    }

    void displayDetails() {
        Product::displayDetails();
        cout << "\nTax Applied: " << taxPercentage << "%";
        cout << "\nDiscount Applied: " << discountPercentage << "%";
        cout << "\nFinal Price (after Tax & Discount): $" << calculateFinalPrice();
        cout << "\n-------------------------------";
    }
};

// --- Main Function ---
int main() {
    int choice, id, count = 0;
    string name;
    double price, tax, disc;
    
    // Using an array of pointers to demonstrate Polymorphism
    Product* cart[10]; 

    cout << "========== SUPERMARKET BILLING SYSTEM ==========" << endl;

    while (true) {
        cout << "\n1. Add Item to Cart";
        cout << "\n2. Show Bill & Checkout";
        cout << "\n3. Exit";
        cout << "\nSelect option: ";
        cin >> choice;

        if (choice == 1) {
            if (count < 10) {
                cout << "\nEnter Product ID: ";
                cin >> id;
                cout << "Enter Product Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter Price: ";
                cin >> price;
                cout << "Enter Tax %: ";
                cin >> tax;
                cout << "Enter Discount %: ";
                cin >> disc;

                // Object Creation
                cart[count] = new SupermarketItem(id, name, price, tax, disc);
                count++;
                cout << "\nItem added to cart successfully!";
            } else {
                cout << "\nCart is full!";
            }
        } 
        else if (choice == 2) {
            double totalBill = 0;
            cout << "\n\n======= YOUR FINAL BILL =======";
            for (int i = 0; i < count; i++) {
                cart[i]->displayDetails(); // Polymorphic call
                totalBill += cart[i]->calculateFinalPrice();
            }
            cout << "\n\nGRAND TOTAL: $" << totalBill;
            cout << "\n===============================";
            break; // Exit after billing
        } 
        else if (choice == 3) {
            break;
        } 
        else {
            cout << "\nInvalid choice! Try again.";
        }
    }

    // Cleanup memory
    for(int i=0; i<count; i++) {
        delete cart[i];
    }

    cout << "\nThank you for shopping with us!" << endl;
    return 0;
}
