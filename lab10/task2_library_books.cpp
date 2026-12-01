// Task 2: Library Book Management System
// Hash Function : Book ID % Table Size
// Collision     : Linear Probing
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Book {
public:
    int bookID;
    string bookTitle;
    string authorName;
    bool occupied;

    Book() : bookID(0), bookTitle(""), authorName(""), occupied(false) {}

    Book(int id, string x, string y)
        : bookID(id), bookTitle(x), authorName(y), occupied(true) {}
};

// ---------- Hash Table class ----------
class BookHashTable {
private:
    Book table[TABLE_SIZE];
    int count;

    // Hash function: key % table size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    BookHashTable() : count(0) {}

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
        table[index] = Book(id, x, y);
        count++;
        cout << "  -> stored at index " << index << endl;
    }

    // Display the final table
    void display() {
        cout << "\n==================== FINAL HASH TABLE ====================\n";
        cout << left << setw(8) << "Index" << setw(18) << "Book ID"
             << setw(26) << "Book Title" << setw(26) << "Author Name" << endl;
        cout << "--------------------------------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied)
                cout << setw(18) << table[i].bookID
                     << setw(26) << table[i].bookTitle
                     << setw(26) << table[i].authorName << endl;
            else
                cout << "---- Empty ----" << endl;
        }
        cout << "====================================================================\n";
    }
};

int main() {
    cout << "Task 2: Library Book Management System\n\n";
    BookHashTable ht;

    ht.insert(301, "Data Structures", "Mark Allen");
    ht.insert(311, "C++ Programming", "Bjarne");
    ht.insert(321, "Database Systems", "Elmasri");
    ht.insert(305, "Computer Networks", "Tanenbaum");
    ht.insert(315, "Operating Systems", "Galvin");
    ht.insert(308, "Artificial Intelligence", "Russell");
    ht.display();
    return 0;
}
