#include<iostream>
#include<string>
#include<ctime>
#include<iomanip>
using namespace std;

const int MAX_BOOKS = 100;
const int MAX_MEMBERS = 100;

struct Book {
    string title;
    string author;
    string ISBN;
    bool available;
};

struct LibraryMember {
    string name;
    int ID;
    string borrowedBooks[MAX_BOOKS] = {""};
};

void displayMenu();
void addBook(Book books[], int &bookCount);
void addMember(LibraryMember members[], int &memberCount);
void borrowBook(Book books[], int bookCount, LibraryMember members[], int memberCount);
void returnBook(Book books[], int bookCount, LibraryMember members[], int memberCount);
void displayInformation(const Book books[], int bookCount, const LibraryMember members[], int memberCount);

int main() {
    Book books[MAX_BOOKS];
    LibraryMember members[MAX_MEMBERS];

    int bookCount = 0;
    int memberCount = 0;

    char choice;

    do {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case '1': addBook(books, bookCount); break;
            case '2': addMember(members, memberCount); break;
            case '3': borrowBook(books, bookCount, members, memberCount); break;
            case '4': returnBook(books, bookCount, members, memberCount); break;
            case '5': displayInformation(books, bookCount, members, memberCount); break;
            case '6': cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != '6');

    return 0;
}

void displayMenu() {
    cout << "\n==== Library System ====\n";
    cout << "1. Add Book\n";
    cout << "2. Add Member\n";
    cout << "3. Borrow Book\n";
    cout << "4. Return Book\n";
    cout << "5. Display Info\n";
    cout << "6. Exit\n";
}

void addBook(Book books[], int &bookCount) {
    cin.ignore();

    cout << "Title: ";
    getline(cin, books[bookCount].title);

    cout << "Author: ";
    getline(cin, books[bookCount].author);

    cout << "ISBN: ";
    getline(cin, books[bookCount].ISBN);

    books[bookCount].available = true;
    bookCount++;

    cout << "Book added!\n";
}

void addMember(LibraryMember members[], int &memberCount) {
    cin.ignore();

    cout << "Name: ";
    getline(cin, members[memberCount].name);

    cout << "ID: ";
    cin >> members[memberCount].ID;

    memberCount++;
    cout << "Member added!\n";
}

void borrowBook(Book books[], int bookCount, LibraryMember members[], int memberCount) {
    int id;
    string isbn;

    cout << "Enter Member ID: ";
    cin >> id;

    int mIndex = -1;
    for (int i = 0; i < memberCount; i++) {
        if (members[i].ID == id) {
            mIndex = i;
            break;
        }
    }

    if (mIndex == -1) {
        cout << "Invalid member!\n";
        return;
    }

    cout << "Enter ISBN: ";
    cin >> isbn;

    int bIndex = -1;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].ISBN == isbn && books[i].available) {
            bIndex = i;
            break;
        }
    }

    if (bIndex == -1) {
        cout << "Book not available!\n";
        return;
    }

    // store in first empty slot
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (members[mIndex].borrowedBooks[i] == "") {
            members[mIndex].borrowedBooks[i] = isbn;
            break;
        }
    }

    books[bIndex].available = false;

    cout << "Book borrowed!\n";
}

void returnBook(Book books[], int bookCount, LibraryMember members[], int memberCount) {
    int id;
    string isbn;

    cout << "Enter Member ID: ";
    cin >> id;

    int mIndex = -1;
    for (int i = 0; i < memberCount; i++) {
        if (members[i].ID == id) {
            mIndex = i;
            break;
        }
    }

    if (mIndex == -1) {
        cout << "Invalid member!\n";
        return;
    }

    cout << "Enter ISBN: ";
    cin >> isbn;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (members[mIndex].borrowedBooks[i] == isbn) {
            members[mIndex].borrowedBooks[i] = "";

            for (int j = 0; j < bookCount; j++) {
                if (books[j].ISBN == isbn) {
                    books[j].available = true;
                    break;
                }
            }

            cout << "Book returned!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

void displayInformation(const Book books[], int bookCount, const LibraryMember members[], int memberCount) {
    cout << "\nBooks:\n";
    for (int i = 0; i < bookCount; i++) {
        cout << books[i].title << " | " << books[i].ISBN
             << " | " << (books[i].available ? "Available" : "Borrowed") << endl;
    }

    cout << "\nMembers:\n";
    for (int i = 0; i < memberCount; i++) {
        cout << members[i].ID << " | " << members[i].name << endl;
    }
}
