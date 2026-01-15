#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool available;

    Book() : id(0), title(), author(), available(true) {}
    Book(int _id, string _title, string _author, bool _available)
        : id(_id), title(std::move(_title)), author(std::move(_author)), available(_available) {}
};

class Library {
private:
    vector<Book> books;
    const string adminPassword = "AASB12";

    void loadFromFile() {
        books.clear();
        ifstream fin("books.txt");
        if (!fin) return;

        string line;
        while (true) {
            // Read ID line
            if (!getline(fin, line)) break;
            if (line.empty()) continue; // skip blank lines
            int id = 0;
            try {
                id = stoi(line);
            } catch (...) {
                continue;
            }

            string title, author, availLine;
            if (!getline(fin, title)) break;
            if (!getline(fin, author)) break;
            if (!getline(fin, availLine)) break;

            bool available = (availLine == "1" || availLine == "true");
            books.emplace_back(id, title, author, available);
        }
    }

    void saveToFile() {
        ofstream fout("books.txt");
        if (!fout) return;
        for (auto &b : books) {
            fout << b.id << '\n'
                 << b.title << '\n'
                 << b.author << '\n'
                 << (b.available ? "1" : "0") << '\n';
        }
    }

    bool adminLogin() {
        string pass;
        cout << "\nEnter Admin Password: ";
        if (!(cin >> pass)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input error.\n";
            return false;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pass == adminPassword) {
            cout << "Admin Login Successful!\n";
            return true;
        } else {
            cout << "Incorrect Password! Access Denied.\n";
            return false;
        }
    }

public:
    Library() {
        loadFromFile();
    }

    // Admin functions
    void addBook() {
        if (!adminLogin()) return;

        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        // Prevent duplicate IDs
        for (auto &b : books) {
            if (b.id == id) {
                cout << "A book with this ID already exists.\n";
                return;
            }
        }

        books.push_back(Book(id, title, author, true));
        saveToFile();

        cout << "Book Added Successfully!\n";
    }

    void deleteBook() {
        if (!adminLogin()) return;

        int id;
        cout << "\nEnter Book ID to Delete: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (auto it = books.begin(); it != books.end(); ++it) {
            if (it->id == id) {
                books.erase(it);
                saveToFile();
                cout << "Book Deleted Successfully!\n";
                return;
            }
        }

        cout << "Book Not Found!\n";
    }

    void updateBook() {
        if (!adminLogin()) return;

        int id;
        cout << "\nEnter Book ID to Update: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (auto &b : books) {
            if (b.id == id) {
                cout << "Enter New Title: ";
                string newTitle;
                getline(cin, newTitle);
                if (!newTitle.empty()) b.title = newTitle;

                cout << "Enter New Author: ";
                string newAuthor;
                getline(cin, newAuthor);
                if (!newAuthor.empty()) b.author = newAuthor;

                saveToFile();
                cout << "Book Updated Successfully!\n";
                return;
            }
        }

        cout << "Book Not Found!\n";
    }

    // User functions
    void viewBooks() {
        cout << "\n--- Book List ---\n";
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        for (auto &b : books) {
            cout << "ID: " << b.id << '\n';
            cout << "Title: " << b.title << '\n';
            cout << "Author: " << b.author << '\n';
            cout << "Available: " << (b.available ? "Yes" : "No") << '\n';
            cout << "-------------------------\n";
        }
    }

    void searchBook() {
        string key;
        cout << "\nEnter Title/Author Keyword: ";
        // Clear leftover newline if any, but do not discard user input
        if (cin.peek() == '\n') cin.ignore(1);
        getline(cin, key);

        if (key.empty()) {
            cout << "No keyword entered.\n";
            return;
        }

        cout << "\n--- Search Results ---\n";
        bool found = false;
        for (auto &b : books) {
            if (b.title.find(key) != string::npos ||
                b.author.find(key) != string::npos) {

                cout << "ID: " << b.id << '\n';
                cout << "Title: " << b.title << '\n';
                cout << "Author: " << b.author << '\n';
                cout << "Available: " << (b.available ? "Yes" : "No") << '\n';
                cout << "-------------------------\n";
                found = true;
            }
        }
        if (!found) cout << "No matching books found.\n";
    }

    void borrowBook() {
        int id;
        cout << "\nEnter Book ID to Borrow: ";
        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (auto &b : books) {
            if (b.id == id) {
                if (b.available) {
                    b.available = false;
                    saveToFile();
                    cout << "Book Borrowed Successfully!\n";
                } else {
                    cout << "Book Already Borrowed!\n";
                }
                return;
            }
        }

        cout << "Book Not Found!\n";
    }
};

int main() {
    Library lib;
    int choice;

    while (true) {
        cout << "\n====== Library Management System ======\n";
        cout << "1. View Books\n";
        cout << "2. Search Book\n";
        cout << "3. Borrow Book\n";
        cout << "4. Add Book (Admin)\n";
        cout << "5. Delete Book (Admin)\n";
        cout << "6. Update Book (Admin)\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: lib.viewBooks(); break;
            case 2: lib.searchBook(); break;
            case 3: lib.borrowBook(); break;
            case 4: lib.addBook(); break;
            case 5: lib.deleteBook(); break;
            case 6: lib.updateBook(); break;
            case 7: cout << "Exiting...\n"; return 0;
            default: cout << "Invalid Choice!\n"; break;
        }
    }
}
