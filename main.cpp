#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int MAX_BOOKS = 50;

int showMenu();
int addBook(string titles[], int pages[], bool finished[], int count);
void viewBooks(string titles[], int pages[], bool finished[], int count);
void searchBook(string titles[], int pages[], bool finished[], int count);
void markFinished(string titles[], bool finished[], int count);
void saveToFile(string titles[], int pages[], bool finished[], int count);
int loadFromFile(string titles[], int pages[], bool finished[]);
int getValidNumber(string message, int minNum, int maxNum);

int main() {
    string titles[MAX_BOOKS];
    int pages[MAX_BOOKS];
    bool finished[MAX_BOOKS];
    int bookCount = 0;

    for (int i = 0; i < MAX_BOOKS; i++) {
        titles[i] = "";
        pages[i] = 0;
        finished[i] = false;
    }

    bookCount = loadFromFile(titles, pages, finished);

    int choice = 0;
    do {
        choice = showMenu();

        if (choice == 1) {
            bookCount = addBook(titles, pages, finished, bookCount);
        } else if (choice == 2) {
            viewBooks(titles, pages, finished, bookCount);
        } else if (choice == 3) {
            searchBook(titles, pages, finished, bookCount);
        } else if (choice == 4) {
            markFinished(titles, finished, bookCount);
        } else if (choice == 5) {
            saveToFile(titles, pages, finished, bookCount);
        } else if (choice == 6) {
            saveToFile(titles, pages, finished, bookCount);
            cout << "Goodbye!" << endl;
        }
    } while (choice != 6);

    return 0;
}

int showMenu() {
    cout << endl << "Reading Log / Book Tracker" << endl;
    cout << "1. Add a book" << endl;
    cout << "2. View all books and stats" << endl;
    cout << "3. Search for a book" << endl;
    cout << "4. Mark a book as finished" << endl;
    cout << "5. Save books to file" << endl;
    cout << "6. Save and exit" << endl;
    return getValidNumber("Pick an option (1-6): ", 1, 6);
}

int getValidNumber(string message, int minNum, int maxNum) {
    int num = 0;
    cout << message;
    while (!(cin >> num) || num < minNum || num > maxNum) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter a number from " << minNum << " to " << maxNum << ": ";
    }
    cin.ignore(10000, '\n');
    return num;
}

int addBook(string titles[], int pages[], bool finished[], int count) {
    if (count >= MAX_BOOKS) {
        cout << "Your book list is full." << endl;
        return count;
    }

    string title = "";
    cout << "Enter book title: ";
    getline(cin, title);
    while (title == "") {
        cout << "Title cannot be blank. Enter book title: ";
        getline(cin, title);
    }

    int pageCount = getValidNumber("Enter number of pages (1-5000): ", 1, 5000);
    int done = getValidNumber("Did you finish it? (1 = Yes, 0 = No): ", 0, 1);

    titles[count] = title;
    pages[count] = pageCount;
    finished[count] = (done == 1);

    cout << "Book added!" << endl;
    return count + 1;
}

void viewBooks(string titles[], int pages[], bool finished[], int count) {
    if (count == 0) {
        cout << "No books saved yet." << endl;
        return;
    }

    int totalPages = 0;
    int finishedCount = 0;

    cout << endl << "--- Your Books ---" << endl;
    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << titles[i]
             << " | Pages: " << pages[i]
             << " | Status: " << (finished[i] ? "Finished" : "Still Reading") << endl;
        totalPages += pages[i];
        if (finished[i]) {
            finishedCount++;
        }
    }

    double average = (double)totalPages / count;
    cout << endl << "Total books: " << count << endl;
    cout << "Books finished: " << finishedCount << endl;
    cout << "Total pages: " << totalPages << endl;
    cout << "Average pages per book: " << average << endl;
}

void searchBook(string titles[], int pages[], bool finished[], int count) {
    if (count == 0) {
        cout << "No books to search." << endl;
        return;
    }

    string searchTitle = "";
    cout << "Enter the exact book title to search: ";
    getline(cin, searchTitle);

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (titles[i] == searchTitle) {
            cout << "Found: " << titles[i]
                 << " (" << pages[i] << " pages, "
                 << (finished[i] ? "Finished" : "Still Reading") << ")" << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Book not found." << endl;
    }
}

void markFinished(string titles[], bool finished[], int count) {
    if (count == 0) {
        cout << "No books in your list." << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << titles[i]
             << " (" << (finished[i] ? "Finished" : "Still Reading") << ")" << endl;
    }

    int choice = getValidNumber("Pick which book number you finished: ", 1, count);
    finished[choice - 1] = true;
    cout << "Updated " << titles[choice - 1] << " to Finished!" << endl;
}

void saveToFile(string titles[], int pages[], bool finished[], int count) {
    ofstream outFile("books_log.txt");
    if (!outFile) {
        cout << "Could not open books_log.txt to save." << endl;
        return;
    }

    outFile << count << endl;
    for (int i = 0; i < count; i++) {
        outFile << titles[i] << endl;
        outFile << pages[i] << endl;
        outFile << (finished[i] ? 1 : 0) << endl;
    }

    outFile.close();
    cout << "Saved " << count << " book(s) to books_log.txt." << endl;
}

int loadFromFile(string titles[], int pages[], bool finished[]) {
    ifstream inFile("books_log.txt");
    if (!inFile) {
        return 0;
    }

    int fileCount = 0;
    if (!(inFile >> fileCount) || fileCount < 0 || fileCount > MAX_BOOKS) {
        inFile.close();
        return 0;
    }
    inFile.ignore(10000, '\n');

    int loaded = 0;
    for (int i = 0; i < fileCount; i++) {
        string title = "";
        int pageCount = 0;
        int done = 0;

        if (!getline(inFile, title) || title == "") {
            break;
        }
        if (!(inFile >> pageCount) || pageCount < 1 || pageCount > 5000) {
            break;
        }
        if (!(inFile >> done) || (done != 0 && done != 1)) {
            break;
        }
        inFile.ignore(10000, '\n');

        titles[loaded] = title;
        pages[loaded] = pageCount;
        finished[loaded] = (done == 1);
        loaded++;
    }

    inFile.close();
    return loaded;
}