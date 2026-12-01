// Task 1: Hospital Patient Registration System
// Hash Function : Patient ID % Table Size
// Collision     : Linear Probing
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

// ---------- Record class ----------
class Patient {
public:
    int patientID;
    string patientName;
    string disease;
    bool occupied;

    Patient() : patientID(0), patientName(""), disease(""), occupied(false) {}

    Patient(int id, string x, string y)
        : patientID(id), patientName(x), disease(y), occupied(true) {}
};

// ---------- Hash Table class ----------
class PatientHashTable {
private:
    Patient table[TABLE_SIZE];
    int count;

    // Hash function: key % table size
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    PatientHashTable() : count(0) {}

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
        table[index] = Patient(id, x, y);
        count++;
        cout << "  -> stored at index " << index << endl;
    }

    // Display the final table
    void display() {
        cout << "\n==================== FINAL HASH TABLE ====================\n";
        cout << left << setw(8) << "Index" << setw(18) << "Patient ID"
             << setw(26) << "Patient Name" << setw(26) << "Disease" << endl;
        cout << "--------------------------------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied)
                cout << setw(18) << table[i].patientID
                     << setw(26) << table[i].patientName
                     << setw(26) << table[i].disease << endl;
            else
                cout << "---- Empty ----" << endl;
        }
        cout << "====================================================================\n";
    }
};

int main() {
    cout << "Task 1: Hospital Patient Registration System\n\n";
    PatientHashTable ht;

    ht.insert(201, "Ahmed", "Fever");
    ht.insert(211, "Sara", "Flu");
    ht.insert(221, "Ali", "Diabetes");
    ht.insert(205, "Hassan", "Allergy");
    ht.insert(215, "Ayesha", "Asthma");
    ht.insert(208, "Bilal", "Fever");
    ht.display();
    return 0;
}
