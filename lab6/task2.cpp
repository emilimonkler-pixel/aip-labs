#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Vvedite razmer massiva n: ";
    cin >> n;

    int* a = new int[n];

    cout << "Vvedite elementy massiva (po neubyvaniyu): ";
    for (int i = 0; i < n; i++) {
        cin >> *(a + i);
    }

    int x;
    cout << "Vvedite chislo x: ";
    cin >> x;

    int pos = -1;
    for (int i = 0; i < n - 1; i++) {
        if (*(a + i) <= x && x <= *(a + i + 1)) {
            pos = i + 1; // Номер элемента (считая с 1)
            break;
        }
    }

    if (pos != -1) {
        cout << "Nomer komponenta i: " << pos << endl;
    } else {
        cout << "Takogo komponenta net" << endl;
    }

    delete[] a;
    return 0;
}
