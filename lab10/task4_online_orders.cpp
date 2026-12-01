// Task 4: Online Shopping Order Management System
// Hash Function : Order ID % Table Size
// Collision     : Linear Probing
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Order {
public:
    int orderID;
    string customerName;
    string productName;
    bool occupied;

    Order() : orderID(0), customerName(""), productName(""), occupied(false) {}

    Order(int id, string x, string y)
        : orderID(id), customerName(x), productName(y), occupied(true) {}
};

// ---------- Hash Table class ----------
class OrderHashTable {
private:
    Order table[TABLE_SIZE];
    int count;

    // Hash function: key % table size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    OrderHashTable() : count(0) {}

    // Insert using Linear Probing
    void insert(int id, string x, string y) {
        if (count == TABLE_SIZE) {
            cout << "Hash Table is full! Cannot insert " << id << endl;
            return;
        }
        int index = hashFunction(id);
        int original = index;

        cout << "Inserting " << setw(4) << id << " (" << x << ")  hash = "
             << id << " % " << TABLE_SIZE << " = " << index;

        while (table[index].occupied) {
            cout << "  -> collision at " << index;
            index = (index + 1) % TABLE_SIZE;   // linear probing
            if (index == original) return;
        }
        table[index] = Order(id, x, y);
        count++;
        cout << "  -> stored at index " << index << endl;
    }

    // Display the final table
    void display() {
        cout << "\n==================== FINAL HASH TABLE ====================\n";
        cout << left << setw(8) << "Index" << setw(18) << "Order ID"
             << setw(26) << "Customer Name" << setw(26) << "Product Name" << endl;
        cout << "--------------------------------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied)
                cout << setw(18) << table[i].orderID
                     << setw(26) << table[i].customerName
                     << setw(26) << table[i].productName << endl;
            else
                cout << "---- Empty ----" << endl;
        }
        cout << "====================================================================\n";
    }
};

int main() {
    cout << "Task 4: Online Shopping Order Management System\n\n";
    OrderHashTable ht;

    ht.insert(501, "Ali", "Laptop");
    ht.insert(511, "Ahmed", "Mobile");
    ht.insert(521, "Sara", "Headphones");
    ht.insert(506, "Bilal", "Keyboard");
    ht.insert(516, "Ayesha", "Mouse");
    ht.insert(526, "Hassan", "Monitor");
    ht.insert(508, "Fatima", "Printer");
    ht.insert(518, "Usman", "Tablet");
    ht.display();
    return 0;
}
