#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int TABLE_SIZE = 10;

// ===============================
// BOOK NODE CLASS
// ===============================

class BookNode {

public:

    int bookID;
    string title;
    BookNode* next;

    BookNode(int id, string name) {

        bookID = id;
        title = name;
        next = nullptr;
    }
};

// ===============================
// HASH TABLE CLASS
// ===============================

class HashTable {

private:

    BookNode* table[TABLE_SIZE];

    // Hash Function
    int HashFunction(int key) {

        return key % TABLE_SIZE;
    }

public:

    // Constructor
    HashTable() {

        for (int i = 0; i < TABLE_SIZE; i++) {

            table[i] = nullptr;
        }
    }

    // ===============================
    // INSERT BOOK
    // ===============================

    void Insert(int id, string title) {

        if (id < 0) {
            cout << "Book ID must be non-negative!\n";
            return;
        }

        int index = HashFunction(id);

        BookNode* current = table[index];

        // Check duplicate ID
        while (current != nullptr) {

            if (current->bookID == id) {

                cout << "Book ID already exists!\n";
                return;
            }

            current = current->next;
        }

        // Create new node
        BookNode* newNode = new BookNode(id, title);

        // Separate Chaining
        newNode->next = table[index];

        table[index] = newNode;

        cout << "Book inserted successfully!\n";
    }

    // ===============================
    // SEARCH BOOK
    // ===============================

    void Search(int id) {

        int index = HashFunction(id);

        BookNode* current = table[index];

        while (current != nullptr) {

            if (current->bookID == id) {

                cout << "\nBook Found!\n";

                cout << "Book ID: "
                     << current->bookID << endl;

                cout << "Title: "
                     << current->title << endl;

                return;
            }

            current = current->next;
        }

        cout << "Book not found!\n";
    }

    // ===============================
    // DELETE BOOK
    // ===============================

    void Remove(int id) {

        int index = HashFunction(id);

        BookNode* current = table[index];

        BookNode* previous = nullptr;

        while (current != nullptr) {

            if (current->bookID == id) {

                // Delete first node
                if (previous == nullptr) {

                    table[index] = current->next;
                }

                // Delete middle or last node
                else {

                    previous->next = current->next;
                }

                delete current;

                cout << "Book deleted successfully!\n";

                return;
            }

            previous = current;

            current = current->next;
        }

        cout << "Book not found!\n";
    }

    // ===============================
    // DISPLAY HASH TABLE
    // ===============================

    void Display() {

        cout << "\n===== COMPLETE HASH TABLE =====\n";

        for (int i = 0; i < TABLE_SIZE; i++) {

            cout << "Index " << i << ": ";

            BookNode* current = table[i];

            while (current != nullptr) {

                cout << "[" << current->bookID
                     << ", " << current->title << "] -> ";

                current = current->next;
            }

            cout << "NULL\n";
        }
    }

    // ===============================
    // DESTRUCTOR
    // ===============================

    ~HashTable() {

        for (int i = 0; i < TABLE_SIZE; i++) {

            BookNode* current = table[i];

            while (current != nullptr) {

                BookNode* temp = current;

                current = current->next;

                delete temp;
            }
        }
    }
};

// ===============================
// MAIN FUNCTION
// ===============================

int main() {

    HashTable library;

    int choice;
    int id;
    string title;

    do {

        cout << "\n================================\n";
        cout << "    LIBRARY MANAGEMENT SYSTEM\n";
        cout << "================================\n";

        cout << "1. Insert Book\n";
        cout << "2. Search Book\n";
        cout << "3. Delete Book\n";
        cout << "4. Display All Books\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {

            cout << "Invalid input! Enter a number.\n";

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (choice) {

        // INSERT
        case 1:

            cout << "Enter Book ID: ";

            if (!(cin >> id)) {

                cout << "Invalid Book ID!\n";

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Book Title: ";

            getline(cin, title);

            library.Insert(id, title);

            break;

        // SEARCH
        case 2:

            cout << "Enter Book ID to search: ";

            if (!(cin >> id)) {

                cout << "Invalid Book ID!\n";

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                break;
            }

            if (id < 0) {
                cout << "Book ID must be non-negative!\n";
                break;
            }

            library.Search(id);

            break;

        // DELETE
        case 3:

            cout << "Enter Book ID to delete: ";

            if (!(cin >> id)) {

                cout << "Invalid Book ID!\n";

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                break;
            }

            if (id < 0) {
                cout << "Book ID must be non-negative!\n";
                break;
            }

            library.Remove(id);

            break;

        // DISPLAY
        case 4:

            library.Display();

            break;

        // EXIT
        case 5:

            cout << "Program terminated.\n";

            break;

        default:

            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
