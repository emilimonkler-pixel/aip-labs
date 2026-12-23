#include <cstdio>
#include <iostream>
using namespace std;

struct Book {
    char author[64];
    char title[64];
    char firm[64];
    int year;
    int pages;
};

int main() {
    int n;
    cout << "Vvedite kolichestvo knig n: ";
    cin >> n;

    Book* books = new Book[n];

    for (int i = 0; i < n; i++) {
        cout << "\nKniga " << i + 1 << endl;
        cout << "Avtor (odnim slovom ili cherez _): ";
        cin >> books[i].author;
        cout << "Nazvanie: ";
        cin >> books[i].title;
        cout << "Izdatelstvo: ";
        cin >> books[i].firm;
        cout << "God izdaniya: ";
        cin >> books[i].year;
        cout << "Stranic: ";
        cin >> books[i].pages;
    }

    FILE* f = fopen("books.txt", "w");
    if (f == NULL) {
        cout << "Oshibka otkrytiya fayla!" << endl;
        delete[] books;
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s %s %s %d %d\n",
                books[i].author, books[i].title, books[i].firm,
                books[i].year, books[i].pages);
    }

    fclose(f);
    delete[] books;
    cout << "Dannye zapisany v books.txt" << endl;
    return 0;
}
