#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Base Class: Item
class Item {
protected:
    string title;
    double price;
public:
    Item(string t, double p) : title(t), price(p) {}
    virtual ~Item() {}
    
    // Virtual function for polymorphism
    virtual void displayDetails() = 0;
};

// Derived Class: Book
class Book : public Item {
private:
    string author;
    int stock;
public:
    Book(string t, double p, string a, int s) : Item(t, p), author(a), stock(s) {}

    void displayDetails() override {
        cout << "Book: " << title << " | Author: " << author 
             << " | Price: $" << price << " | Stock: " << stock << endl;
    }

    string getTitle() { return title; }
    void reduceStock() { if(stock > 0) stock--; }
    int getStock() { return stock; }
};

// Main System Class
class BookShop {
private:
    vector<Book*> inventory;
public:
    void addBook(Book* b) {
        inventory.push_back(b);
    }

    void showInventory() {
        cout << "\n--- Current Bookshop Inventory ---" << endl;
        for (size_t i = 0; i < inventory.size(); i++) {
            inventory[i]->displayDetails();
        }
    }

    void purchaseBook(string title) {
        for (size_t i = 0; i < inventory.size(); i++) {
            if (inventory[i]->getTitle() == title) {
                if (inventory[i]->getStock() > 0) {
                    inventory[i]->reduceStock();
                    cout << "Success! Purchased: " << title << endl;
                } else {
                    cout << "Sorry, " << title << " is out of stock!" << endl;
                }
                return;
            }
        }
        cout << "Book not found!" << endl;
    }

    ~BookShop() {
        for (size_t i = 0; i < inventory.size(); i++) delete inventory[i];
    }
};

int main() {
    BookShop myShop;

    // Adding books (Objects)
    myShop.addBook(new Book("shayad", 45.0, "jaun alia", 5));
    myShop.addBook(new Book("bachpan ka december", 30.0, "khalil", 3));

    // Show menu
    myShop.showInventory();

    // Perform a purchase
    cout << "\n--- Processing Purchase ---" << endl;
    myShop.purchaseBook("C++ Primer");
    
    // Show updated stock
    myShop.showInventory();

    return 0;
}
