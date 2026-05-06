#include<iostream>
#include<string>
#include<fstream>
using namespace std;

//EMMA (ISBN001), NIGHT (ISBN002) AND DRACULA (ISBN003) are already available books in the library.
struct Library
{
    string title;
    string ISBN;
    string author;
    string publisher;
    int copies;
    int edition;
};

int BooksCount = 0;
int BooksMax = 100;
Library Book[100];


void saveToFile()
{
    ofstream fout("library.txt");

    if (!fout)
    {
        cout << "Error saving file!" << endl;
        return;
    }

    fout << BooksCount << endl;

    for (int i = 0; i < BooksCount; i++)
    {
        fout << Book[i].title << endl;
        fout << Book[i].ISBN << endl;
        fout << Book[i].author << endl;
        fout << Book[i].publisher << endl;
        fout << Book[i].copies << endl;
        fout << Book[i].edition << endl;
    }

    fout.close();
}

void loadFromFile()
{
    ifstream fin("library.txt");

    if (!fin)
    {
        cout << "No previous file found. Loading preloaded books..." << endl;
        return;
    }

    fin >> BooksCount;
    fin.ignore();  

    for (int i = 0; i < BooksCount; i++)
    {
        getline(fin, Book[i].title);
        getline(fin, Book[i].ISBN);
        getline(fin, Book[i].author);
        getline(fin, Book[i].publisher);
        fin >> Book[i].copies;
        fin >> Book[i].edition;
        fin.ignore();
    }

    fin.close();
}


void preloadedBooks()
{
    Book[0].title = "Emma";
    Book[0].ISBN = "ISBN001";
    Book[0].author = "Jane Austen";
    Book[0].publisher = "Union Square";
    Book[0].copies = 9;
    Book[0].edition = 2003;

    Book[1].title = "Night";
    Book[1].ISBN = "ISBN002";
    Book[1].author = "Elie";
    Book[1].publisher = "Bantam Books";
    Book[1].copies = 5;
    Book[1].edition = 2007;

    Book[2].title = "Dracula";
    Book[2].ISBN = "ISBN003";
    Book[2].author = "Bram Stoker";
    Book[2].publisher = "Puffin Books";
    Book[2].copies = 4;
    Book[2].edition = 2004;

    BooksCount = 3;
}


void addBook()
{
    if (BooksCount >= BooksMax)
    {
        cout << "LIBRARY IS FULL. No space for this book. " << endl;
        return;
    }
    cin.ignore();
    cout << "Enter Book Title: ";
    getline(cin, Book[BooksCount].title);
    cout << "Enter Book ISBN: ";
    getline(cin, Book[BooksCount].ISBN);
    cout << "Enter Author Name: ";
    getline(cin, Book[BooksCount].author);
    cout << "Enter Publisher: ";
    getline(cin, Book[BooksCount].publisher);
    cout << "Enter Number of Copies: ";
    cin >> Book[BooksCount].copies;
    cout << "Enter Edition: ";
    cin >> Book[BooksCount].edition;

    BooksCount++;
    saveToFile();
    cout << "BOOK SUCCESFULLY ADDED! " << endl;
}

void deleteBook()
{
    cin.ignore();
    string isbn;
    cout << "Enter ISBN to delete: ";
    getline(cin, isbn);

    for (int i = 0; i < BooksCount; i++) {
        if (Book[i].ISBN == isbn) {
            for (int j = i; j < BooksCount - 1; j++)
                Book[j] = Book[j + 1];

            BooksCount--;
            saveToFile();
            cout << "BOOK SUCCESSFULLY DELETED! " << endl;
            return;
        }
    }
    cout << "BOOK NOT FOUND :( " << endl;
}

void modifyBook()
{
    cin.ignore();
    string isbn;
    cout << "Enter ISBN to modify: ";
    getline(cin, isbn);

    for (int i = 0; i < BooksCount; i++) {
        if (Book[i].ISBN == isbn) {
            cout << "\nEnter New Title: ";
            getline(cin, Book[i].title);
            cout << "Enter New Author: ";
            getline(cin, Book[i].author);
            cout << "Enter New Publisher: ";
            getline(cin, Book[i].publisher);
            cout << "Enter New Copies: ";
            cin >> Book[i].copies;
            cout << "Enter New Edition: ";
            cin >> Book[i].edition;

            saveToFile();
            cout << "BOOK INFO MODIFIED SUCCESFULLY!" << endl;
            return;
        }
    }
    cout << "BOOK NOT FOUND :( " << endl;
}

void searchBookByISBN()
{
    cin.ignore();
    string isbn;
    cout << "Enter ISBN to search: ";
    getline(cin, isbn);

    for (int i = 0; i < BooksCount; i++) {
        if (Book[i].ISBN == isbn) {
            cout << "\nBOOK FOUND!" << endl;
            cout << "Title: " << Book[i].title << endl;
            cout << "Author: " << Book[i].author << endl;
            cout << "Publisher: " << Book[i].publisher << endl;
            cout << "Copies: " << Book[i].copies << endl;
            cout << "Edition: " << Book[i].edition << endl;
            return;
        }
    }
    cout << "BOOK NOT FOUND :( " << endl;
}

void searchBookByTitle()
{
    cin.ignore();
    string title;
    cout << "Enter Title to search: ";
    getline(cin, title);

    for (int i = 0; i < BooksCount; i++) {
        if (Book[i].title == title) {
            cout << "\nBOOK FOUND!" << endl;
            cout << "ISBN: " << Book[i].ISBN << endl;
            cout << "Author: " << Book[i].author << endl;
            cout << "Publisher: " << Book[i].publisher << endl;
            cout << "Copies: " << Book[i].copies << endl;
            cout << "Edition: " << Book[i].edition << endl;
            return;
        }
    }
    cout << "BOOK NOT FOUND! :( " << endl;
}

void sortByTitle()
{
    for (int i = 0; i < BooksCount - 1; i++) {
        for (int j = i + 1; j < BooksCount; j++) {
            if (Book[i].title > Book[j].title) {
                swap(Book[i], Book[j]);
            }
        }
    }
    saveToFile();
    cout << "BOOKS ARE SORTED ALPHABETICALLY! " << endl;
}

void sortByEdition()
{
    cin.ignore();
    string title;
    cout << "Enter title to sort by edition: ";
    getline(cin, title);

    for (int i = 0; i < BooksCount - 1; i++) {
        for (int j = i + 1; j < BooksCount; j++) {
            if (Book[i].title == title && Book[j].title == title) {
                if (Book[i].edition > Book[j].edition)
                    swap(Book[i], Book[j]);
            }
        }
    }
    saveToFile();
    cout << "BOOKS WITH SAME TITLE ARE SORTED BY EDITION!" << endl;
}

void borrowBook()
{
    cin.ignore();
    string isbn;
    cout << "Enter ISBN to borrow: ";
    getline(cin, isbn);

    for (int i = 0; i < BooksCount; i++) {
        if (Book[i].ISBN == isbn) {
            if (Book[i].copies > 0) {
                Book[i].copies--;
                saveToFile();
                cout << "BOOK BORROWED SUCCESSFULLY! " << endl;
            }
            else {
                cout << "COPY UNAVAILABLE! " << endl;
            }
            return;
        }
    }
    cout << "BOOK NOT FOUND! :(" << endl;
}

void returnBook()
{
    cin.ignore();
    string isbn;
    cout << "Enter ISBN to return: ";
    getline(cin, isbn);

    for (int i = 0; i < BooksCount; i++) {
        if (Book[i].ISBN == isbn) {
            Book[i].copies++;
            saveToFile();
            cout << "BOOK SUCCESSFULLY RETURNED." << endl;
            return;
        }
    }
    cout << "BOOK NOT FOUND! :( " << endl;
}

void displayBooks()
{
    if (BooksCount == 0) {
        cout << "There is no book to display :(" << endl;
        return;
    }

    cout << "         ALL BOOKS " << endl;
    for (int i = 0; i < BooksCount; i++) {
        cout << "Book " << i + 1 << ":" << endl;
        cout << "Title: " << Book[i].title << endl;
        cout << "ISBN: " << Book[i].ISBN << endl;
        cout << "Author: " << Book[i].author << endl;
        cout << "Publisher: " << Book[i].publisher << endl;
        cout << "Copies: " << Book[i].copies << endl;
        cout << "Edition: " << Book[i].edition << endl;
        cout << endl;
    }
}



int main()
{
    preloadedBooks();
    loadFromFile();

    int choice;
    cout << "             LIBRARY MANAGEMENT SYSTEM" << endl << endl;

    do {
        cout << endl;
        cout << "SYSTEM MENU" << endl;
        cout << "0. EXIT." << endl;
        cout << "1. Add new books." << endl;
        cout << "2. Delete a book by ISBN." << endl;
        cout << "3. Modify book information." << endl;
        cout << "4. Search for a book by ISBN." << endl;
        cout << "5. Search for a book by Title." << endl;
        cout << "6. Sort books alphabteically by title." << endl;
        cout << "7. Sort books by edition & same title." << endl;
        cout << "8. Borrow Book." << endl;
        cout << "9. Return Book." << endl;
        cout << "10. Display Book." << endl;
        cout << "Enter your required operation no. (0-10) : ";

        cin >> choice;

        if (choice == 1)
            addBook();
        else if (choice == 2)
            deleteBook();
        else if (choice == 3)
            modifyBook();
        else if (choice == 4)
            searchBookByISBN();
        else if (choice == 5)
            searchBookByTitle();
        else if (choice == 6)
            sortByTitle();
        else if (choice == 7)
            sortByEdition();
        else if (choice == 8)
            borrowBook();
        else if (choice == 9)
            returnBook();
        else if (choice == 10)
            displayBooks();
        else if (choice == 0)
            cout << "Program Exited!";
        else
            cout << "Invalid Choice!";

    } while (choice != 0);
}
