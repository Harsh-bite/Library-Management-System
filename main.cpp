#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool issued;
    int issuedTo;

    Book(int i = 0, string t = "", string a = "")
        : id(i), title(t), author(a), issued(false), issuedTo(-1) {}
};

struct Member {
    int id;
    string name;
    Member(int i = 0, string n = "") : id(i), name(n) {}
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    const string bookFile = "books.txt";
    const string memberFile = "members.txt";

    void saveBooks() {
        ofstream out(bookFile);
        for (const auto& b : books)
            out << b.id << "|" << b.title << "|" << b.author << "|"
                << b.issued << "|" << b.issuedTo << "\n";
    }

    void saveMembers() {
        ofstream out(memberFile);
        for (const auto& m : members)
            out << m.id << "|" << m.name << "\n";
    }

    void loadData() {
        books.clear();
        members.clear();

        ifstream bin(bookFile);
        string line;
        while (getline(bin, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            size_t p4 = line.find('|', p3 + 1);
            if (p1 == string::npos || p2 == string::npos ||
                p3 == string::npos || p4 == string::npos) continue;

            Book b;
            b.id = stoi(line.substr(0, p1));
            b.title = line.substr(p1 + 1, p2 - p1 - 1);
            b.author = line.substr(p2 + 1, p3 - p2 - 1);
            b.issued = stoi(line.substr(p3 + 1, p4 - p3 - 1));
            b.issuedTo = stoi(line.substr(p4 + 1));
            books.push_back(b);
        }

        ifstream min(memberFile);
        while (getline(min, line)) {
            if (line.empty()) continue;
            size_t p = line.find('|');
            if (p == string::npos) continue;
            members.emplace_back(stoi(line.substr(0, p)), line.substr(p + 1));
        }
    }

    Book* findBook(int id) {
        for (auto& b : books)
            if (b.id == id) return &b;
        return nullptr;
    }

    Member* findMember(int id) {
        for (auto& m : members)
            if (m.id == id) return &m;
        return nullptr;
    }

public:
    Library() { loadData(); }

    void addBook() {
        int id;
        string title, author;
        cout << "Enter book ID: ";
        cin >> id;
        cin.ignore();
        if (findBook(id)) {
            cout << "Book ID already exists.\n";
            return;
        }
        cout << "Enter title: ";
        getline(cin, title);
        cout << "Enter author: ";
        getline(cin, author);
        books.emplace_back(id, title, author);
        saveBooks();
        cout << "Book added successfully.\n";
    }

    void addMember() {
        int id;
        string name;
        cout << "Enter member ID: ";
        cin >> id;
        cin.ignore();
        if (findMember(id)) {
            cout << "Member ID already exists.\n";
            return;
        }
        cout << "Enter member name: ";
        getline(cin, name);
        members.emplace_back(id, name);
        saveMembers();
        cout << "Member added successfully.\n";
    }

    void showBooks() const {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        cout << "\n--- Book List ---\n";
        for (const auto& b : books) {
            cout << "ID: " << b.id
                 << " | Title: " << b.title
                 << " | Author: " << b.author
                 << " | Status: " << (b.issued ? "Issued" : "Available");
            if (b.issued) cout << " | Member ID: " << b.issuedTo;
            cout << "\n";
        }
    }

    void showMembers() const {
        if (members.empty()) {
            cout << "No members registered.\n";
            return;
        }
        cout << "\n--- Member List ---\n";
        for (const auto& m : members)
            cout << "ID: " << m.id << " | Name: " << m.name << "\n";
    }

    void searchBook() const {
        string query;
        cin.ignore();
        cout << "Enter title or author to search: ";
        getline(cin, query);

        string q = query;
        transform(q.begin(), q.end(), q.begin(),
                  [](unsigned char c) { return tolower(c); });

        bool found = false;
        for (const auto& b : books) {
            string title = b.title, author = b.author;
            transform(title.begin(), title.end(), title.begin(),
                      [](unsigned char c) { return tolower(c); });
            transform(author.begin(), author.end(), author.begin(),
                      [](unsigned char c) { return tolower(c); });

            if (title.find(q) != string::npos || author.find(q) != string::npos) {
                cout << "ID: " << b.id << " | " << b.title
                     << " | " << b.author
                     << " | " << (b.issued ? "Issued" : "Available") << "\n";
                found = true;
            }
        }
        if (!found) cout << "No matching book found.\n";
    }

    void issueBook() {
        int bookId, memberId;
        cout << "Enter book ID: ";
        cin >> bookId;
        cout << "Enter member ID: ";
        cin >> memberId;

        Book* b = findBook(bookId);
        Member* m = findMember(memberId);

        if (!b) { cout << "Book not found.\n"; return; }
        if (!m) { cout << "Member not found.\n"; return; }
        if (b->issued) { cout << "Book is already issued.\n"; return; }

        b->issued = true;
        b->issuedTo = memberId;
        saveBooks();
        cout << "Book issued successfully to " << m->name << ".\n";
    }

    void returnBook() {
        int bookId;
        cout << "Enter book ID: ";
        cin >> bookId;

        Book* b = findBook(bookId);
        if (!b) { cout << "Book not found.\n"; return; }
        if (!b->issued) { cout << "Book is not currently issued.\n"; return; }

        b->issued = false;
        b->issuedTo = -1;
        saveBooks();
        cout << "Book returned successfully.\n";
    }

    void run() {
        int choice;
        do {
            cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
            cout << "1. Add Book\n";
            cout << "2. Add Member\n";
            cout << "3. Display Books\n";
            cout << "4. Display Members\n";
            cout << "5. Search Book by Title/Author\n";
            cout << "6. Issue Book\n";
            cout << "7. Return Book\n";
            cout << "8. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addBook(); break;
                case 2: addMember(); break;
                case 3: showBooks(); break;
                case 4: showMembers(); break;
                case 5: searchBook(); break;
                case 6: issueBook(); break;
                case 7: returnBook(); break;
                case 8: cout << "Thank you for using the system.\n"; break;
                default: cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 8);
    }
};

int main() {
    Library library;
    library.run();
    return 0;
}
