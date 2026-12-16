
#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool available;
};

vector<Book> books;

// Add a new book
void addBook() {
    Book b;

    cout << "Enter Book ID: ";
    if (!(cin >> b.id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Book ID!\n";
        return;
    }

    if (b.id <= 0) {
        cout << "Book ID must be positive!\n";
        return;
    }

    // Prevent duplicate Book IDs
    for (const Book& existing : books) {
        if (existing.id == b.id) {
            cout << "Error: Book ID already exists!\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    cout << "Enter Author Name: ";
    getline(cin, b.author);

    b.available = true;
    books.push_back(b);

    cout << "Book added successfully!\n";
}

// Display all books
void displayBooks() {
    if (books.empty()) {
        cout << "No books available.\n";
        return;
    }

    for (const Book& b : books) {
        cout << "\nBook ID: " << b.id;
        cout << "\nTitle: " << b.title;
        cout << "\nAuthor: " << b.author;
        cout << "\nAvailability: "
             << (b.available ? "Available" : "Issued");
        cout << "\n----------------------\n";
    }
}

// Search book by ID
void searchBook() {
    int id;

    cout << "Enter Book ID to search: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Book ID!\n";
        return;
    }

    if (id <= 0) {
        cout << "Book ID must be positive!\n";
        return;
    }

    for (const Book& b : books) {
        if (b.id == id) {
            cout << "\nBook Found!\n";
            cout << "ID: " << b.id << endl;
            cout << "Title: " << b.title << endl;
            cout << "Author: " << b.author << endl;
            cout << "Status: "
                 << (b.available ? "Available" : "Issued")
                 << endl;
            return;
        }
    }

    cout << "Book not found!\n";
}

// Issue a book
void issueBook() {
    int id;

    cout << "Enter Book ID to issue: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Book ID!\n";
        return;
    }

    if (id <= 0) {
        cout << "Book ID must be positive!\n";
        return;
    }

    for (Book& b : books) {
        if (b.id == id) {
            if (!b.available) {
                cout << "Book is already issued!\n";
                return;
            }

            b.available = false;
            cout << "Book issued successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

// Return a book
void returnBook() {
    int id;

    cout << "Enter Book ID to return: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Book ID!\n";
        return;
    }

    if (id <= 0) {
        cout << "Book ID must be positive!\n";
        return;
    }

    for (Book& b : books) {
        if (b.id == id) {
            if (b.available) {
                cout << "Book is already available!\n";
                return;
            }

            b.available = true;
            cout << "Book returned successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

// Main program
int main() {
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGER =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 0:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
