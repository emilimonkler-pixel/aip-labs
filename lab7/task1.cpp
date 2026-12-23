#include <iostream>
#include <string>
using namespace std;

struct Disciplina {
    string name;
    int mark;
};

struct Student {
    string fio;
    Disciplina subjects[4];
};

int main() {
    int n;
    cout << "Vvedite kolichestvo studentov n: ";
    cin >> n;

    Student* group = new Student[n];

    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << endl;
        cout << "Vvedite familiyu: ";
        cin >> group[i].fio;

        for (int j = 0; j < 4; j++) {
            cout << "Nazvanie predmeta " << j + 1 << " i ocenka: ";
            cin >> group[i].subjects[j].name >> group[i].subjects[j].mark;
        }
    }

    cout << "\nSpisok studentov:" << endl;
    for (int i = 0; i < n; i++) {
        cout << group[i].fio << ": ";
        for (int j = 0; j < 4; j++) {
            cout << group[i].subjects[j].name << " (" << group[i].subjects[j].mark << ") ";
        }
        cout << endl;
    }

    string target;
    cout << "\nVvedite nazvanie predmeta dlya poiska: ";
    cin >> target;

    int bad_count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 4; j++) {
            if (group[i].subjects[j].name == target && group[i].subjects[j].mark <= 2) {
                bad_count++;
                break;
            }
        }
    }

    cout << "Kolichestvo studentov s neudom po predmetu " << target << ": " << bad_count << endl;

    delete[] group;
    return 0;
}
