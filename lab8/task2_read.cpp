#include <cstdio>
#include <iostream>
using namespace std;

struct BookNode {
    char author[64];
    char title[64];
    char firm[64];
    int year;
    int pages;
    BookNode* next;
};

int main() {
    FILE* f = fopen("books.txt", "r");
    if (f == NULL) {
        cout << "Fayl books.txt ne nayden!" << endl;
        return 1;
    }

    BookNode* head = NULL;
    BookNode* tail = NULL;

    while (true) {
        BookNode* node = new BookNode;
        if (fscanf(f, "%63s %63s %63s %d %d",
                   node->author, node->title, node->firm,
                   &node->year, &node->pages) != 5) {
            delete node;
            break;
        }
        node->next = NULL;

        if (head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    fclose(f);

    cout << "Spisok knig iz fayla:" << endl;
    BookNode* cur = head;
    while (cur != NULL) {
        cout << cur->author << " | " << cur->title << " | "
             << cur->firm << " | " << cur->year << " | " << cur->pages << " str." << endl;
        BookNode* tmp = cur;
        cur = cur->next;
        delete tmp;
    }

    return 0;
}
