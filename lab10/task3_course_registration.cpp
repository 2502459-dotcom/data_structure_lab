// Task 3: University Course Registration System
// Hash Function : Registration ID % Table Size
// Collision     : Linear Probing
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Registration {
public:
    int registrationID;
    string studentName;
    string courseCode;
    bool occupied;

    Registration() : registrationID(0), studentName(""), courseCode(""), occupied(false) {}

    Registration(int id, string x, string y)
        : registrationID(id), studentName(x), courseCode(y), occupied(true) {}
};

// ---------- Hash Table class ----------
class RegistrationHashTable {
private:
    Registration table[TABLE_SIZE];
    int count;

    // Hash function: key % table size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    RegistrationHashTable() : count(0) {}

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
        table[index] = Registration(id, x, y);
        count++;
        cout << "  -> stored at index " << index << endl;
    }

    // Display the final table
    void display() {
        cout << "\n==================== FINAL HASH TABLE ====================\n";
        cout << left << setw(8) << "Index" << setw(18) << "Registration ID"
             << setw(26) << "Student Name" << setw(26) << "Course Code" << endl;
        cout << "--------------------------------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied)
                cout << setw(18) << table[i].registrationID
                     << setw(26) << table[i].studentName
                     << setw(26) << table[i].courseCode << endl;
            else
                cout << "---- Empty ----" << endl;
        }
        cout << "====================================================================\n";
    }
};

int main() {
    cout << "Task 3: University Course Registration System\n\n";
    RegistrationHashTable ht;

    ht.insert(401, "Usman", "CS101");
    ht.insert(411, "Fatima", "AI201");
    ht.insert(421, "Hamza", "SE301");
    ht.insert(406, "Zain", "CS102");
    ht.insert(416, "Maryam", "AI202");
    ht.insert(426, "Hassan", "SE302");
    ht.insert(408, "Ayesha", "CS103");
    ht.display();
    return 0;
}
