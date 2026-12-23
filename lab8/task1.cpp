#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
using namespace std;

struct StudentInfo {
    int id;
    char fio[35];
    char birth[15];
};

struct MarksInfo {
    int id;
    int m[4];
};

struct FullRecord {
    int id;
    char fio[35];
    char birth[15];
    int m[4];
};

double avgMark(const FullRecord& r) {
    return (r.m[0] + r.m[1] + r.m[2] + r.m[3]) / 4.0;
}

void createSampleFilesIfMissing() {
    ifstream f1("students.txt");
    if (!f1.good()) {
        ofstream out1("students.txt");
        out1 << "1023061;Graneva Olga Mihailovna;12.05.1994\n";
        out1 << "1023226;Zhuravlev Anton Igorevich;17.01.1994\n";
        out1 << "1023124;Timoshenko Yulia Sergeevna;09.12.1993\n";
        out1 << "1023143;Karlovich Andrey Ivanovich;18.03.1995\n";
        out1 << "1023034;Miheev Semen Sergeevich;19.12.1993\n";
        out1 << "1023033;Sobolev Pavel Alekseevich;21.11.1993\n";
        out1.close();
    }
    ifstream f2("marks.txt");
    if (!f2.good()) {
        ofstream out2("marks.txt");
        out2 << "1023061;8;7;6;9\n";
        out2 << "1023226;7;7;7;7\n";
        out2 << "1023124;9;9;9;10\n";
        out2 << "1023143;4;5;4;6\n";
        out2 << "1023034;6;6;6;6\n";
        out2 << "1023033;10;10;9;10\n";
        out2.close();
    }
}

// Первая функция: перевод текстовых файлов в бинарные
void textToBinary() {
    createSampleFilesIfMissing();

    ifstream in1("students.txt");
    ofstream out1("students.bin", ios::binary);
    char line[128];
    while (in1.getline(line, 128)) {
        if (strlen(line) < 3) continue;
        StudentInfo s;
        char* p = strtok(line, ";");
        s.id = atoi(p);
        p = strtok(NULL, ";");
        strncpy(s.fio, p, 34); s.fio[34] = '\0';
        p = strtok(NULL, ";\r\n");
        strncpy(s.birth, p, 14); s.birth[14] = '\0';
        out1.write((char*)&s, sizeof(StudentInfo));
    }
    in1.close();
    out1.close();

    ifstream in2("marks.txt");
    ofstream out2("marks.bin", ios::binary);
    while (in2.getline(line, 128)) {
        if (strlen(line) < 3) continue;
        MarksInfo mk;
        char* p = strtok(line, ";");
        mk.id = atoi(p);
        for (int i = 0; i < 4; i++) {
            p = strtok(NULL, ";\r\n");
            mk.m[i] = atoi(p);
        }
        out2.write((char*)&mk, sizeof(MarksInfo));
    }
    in2.close();
    out2.close();
}

// Вторая функция: сортировка, слияние в M1.bin, меню и запись в M2.bin
void processBinaryData() {
    // 1. Первый файл считываем в память и сортируем по зачетке
    ifstream f1("students.bin", ios::binary);
    StudentInfo st[100];
    int n = 0;
    while (f1.read((char*)&st[n], sizeof(StudentInfo))) n++;
    f1.close();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (st[j].id > st[j + 1].id) {
                StudentInfo tmp = st[j]; st[j] = st[j + 1]; st[j + 1] = tmp;
            }
        }
    }

    // 2. Второй файл сортируем прямо на диске (без загрузки целиком в память)
    fstream f2("marks.bin", ios::in | ios::out | ios::binary);
    f2.seekg(0, ios::end);
    int m = f2.tellg() / sizeof(MarksInfo);
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - i - 1; j++) {
            MarksInfo a, b;
            f2.seekg(j * sizeof(MarksInfo), ios::beg);
            f2.read((char*)&a, sizeof(MarksInfo));
            f2.read((char*)&b, sizeof(MarksInfo));
            if (a.id > b.id) {
                f2.seekp(j * sizeof(MarksInfo), ios::beg);
                f2.write((char*)&b, sizeof(MarksInfo));
                f2.write((char*)&a, sizeof(MarksInfo));
            }
        }
    }

    // 3. Слияние за O(n + m) в M1.bin
    ofstream m1("M1.bin", ios::binary);
    int i = 0, j = 0;
    MarksInfo curM;
    if (m > 0) {
        f2.seekg(0, ios::beg);
        f2.read((char*)&curM, sizeof(MarksInfo));
    }
    while (i < n && j < m) {
        if (st[i].id == curM.id) {
            FullRecord rec;
            rec.id = st[i].id;
            strcpy(rec.fio, st[i].fio);
            strcpy(rec.birth, st[i].birth);
            for (int k = 0; k < 4; k++) rec.m[k] = curM.m[k];
            m1.write((char*)&rec, sizeof(FullRecord));
            i++; j++;
            if (j < m) f2.read((char*)&curM, sizeof(MarksInfo));
        } else if (st[i].id < curM.id) {
            i++;
        } else {
            j++;
            if (j < m) f2.read((char*)&curM, sizeof(MarksInfo));
        }
    }
    f2.close();
    m1.close();

    // Загрузка M1.bin в оперативную память
    ifstream inM1("M1.bin", ios::binary);
    FullRecord arr[100];
    int count = 0;
    while (inM1.read((char*)&arr[count], sizeof(FullRecord))) count++;
    inM1.close();

    int choice = -1;
    while (choice != 0) {
        cout << "\n--- МЕНЮ ОБРАБОТКИ ---\n";
        cout << "1. Показать всех студентов\n";
        cout << "2. Студенты, у которых хотя бы одна оценка равна 4\n";
        cout << "3. Студенты, сдавшие сессию на 9 и 10\n";
        cout << "4. Самый длинный список с одинаковой датой рождения\n";
        cout << "5. Студенты, у которых все оценки одинаковые\n";
        cout << "6. Студенты с наибольшим средним баллом\n";
        cout << "7. Поменять местами мин. и макс. средний балл\n";
        cout << "8. Упорядочить по среднему баллу\n";
        cout << "9. Удалить записи по имени студента\n";
        cout << "0. Сохранить в M2.bin и выйти\n";
        cout << "Выберите пункт: ";
        cin >> choice;

        if (choice == 1) {
            for (int k = 0; k < count; k++) {
                cout << arr[k].id << " | " << arr[k].fio << " | " << arr[k].birth << " | "
                     << arr[k].m[0] << " " << arr[k].m[1] << " " << arr[k].m[2] << " " << arr[k].m[3] << endl;
            }
        } else if (choice == 2) {
            for (int k = 0; k < count; k++) {
                if (arr[k].m[0] == 4 || arr[k].m[1] == 4 || arr[k].m[2] == 4 || arr[k].m[3] == 4)
                    cout << arr[k].fio << endl;
            }
        } else if (choice == 3) {
            for (int k = 0; k < count; k++) {
                bool ok = true;
                for (int x = 0; x < 4; x++) if (arr[k].m[x] < 9) ok = false;
                if (ok) cout << arr[k].fio << endl;
            }
        } else if (choice == 4) {
            int maxCnt = 0;
            char bestDate[15] = "";
            for (int k = 0; k < count; k++) {
                int c = 0;
                for (int l = 0; l < count; l++)
                    if (strcmp(arr[k].birth, arr[l].birth) == 0) c++;
                if (c > maxCnt) { maxCnt = c; strcpy(bestDate, arr[k].birth); }
            }
            cout << "Дата " << bestDate << " (" << maxCnt << " чел.):\n";
            for (int k = 0; k < count; k++)
                if (strcmp(arr[k].birth, bestDate) == 0) cout << arr[k].fio << endl;
        } else if (choice == 5) {
            for (int k = 0; k < count; k++) {
                if (arr[k].m[0] == arr[k].m[1] && arr[k].m[1] == arr[k].m[2] && arr[k].m[2] == arr[k].m[3])
                    cout << arr[k].fio << " (оценка " << arr[k].m[0] << ")\n";
            }
        } else if (choice == 6) {
            double mx = -1;
            for (int k = 0; k < count; k++) if (avgMark(arr[k]) > mx) mx = avgMark(arr[k]);
            for (int k = 0; k < count; k++) if (avgMark(arr[k]) == mx) cout << arr[k].fio << " (" << mx << ")\n";
        } else if (choice == 7 && count > 1) {
            int imin = 0, imax = 0;
            for (int k = 1; k < count; k++) {
                if (avgMark(arr[k]) < avgMark(arr[imin])) imin = k;
                if (avgMark(arr[k]) > avgMark(arr[imax])) imax = k;
            }
            FullRecord tmp = arr[imin]; arr[imin] = arr[imax]; arr[imax] = tmp;
            cout << "Записи поменяны местами.\n";
        } else if (choice == 8) {
            for (int k = 0; k < count - 1; k++) {
                for (int l = 0; l < count - k - 1; l++) {
                    if (avgMark(arr[l]) > avgMark(arr[l + 1])) {
                        FullRecord tmp = arr[l]; arr[l] = arr[l + 1]; arr[l + 1] = tmp;
                    }
                }
            }
            cout << "Отсортировано по среднему баллу.\n";
        } else if (choice == 9) {
            char name[20];
            cout << "Введите имя для удаления: ";
            cin >> name;
            int newCount = 0;
            for (int k = 0; k < count; k++) {
                if (strstr(arr[k].fio, name) == NULL) {
                    arr[newCount++] = arr[k];
                }
            }
            count = newCount;
            cout << "Удаление выполнено.\n";
        }
    }

    ofstream outM2("M2.bin", ios::binary);
    for (int k = 0; k < count; k++) {
        outM2.write((char*)&arr[k], sizeof(FullRecord));
    }
    outM2.close();
}

// Третья функция: преобразование M2.bin в текстовый файл result.txt
void binaryToText() {
    ifstream in("M2.bin", ios::binary);
    ofstream out("result.txt");
    FullRecord r;
    while (in.read((char*)&r, sizeof(FullRecord))) {
        out << r.id << ";" << r.fio << ";" << r.birth << ";"
            << r.m[0] << ";" << r.m[1] << ";" << r.m[2] << ";" << r.m[3] << "\n";
    }
    in.close();
    out.close();
    cout << "Итоговый файл result.txt успешно создан.\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
    textToBinary();
    processBinaryData();
    binaryToText();
    return 0;
}
