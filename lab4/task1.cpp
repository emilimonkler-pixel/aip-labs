#include <iostream>
using namespace std;

int main() {
    int k;
    cout << "Vvedite k: ";
    cin >> k;

    int a[100];
    cout << "Vvedite elementy massiva: ";
    for (int i = 0; i < k; i++) {
        cin >> a[i];
    }

    cout << "Chisla, vkhodyashchie odin raz: ";
    for (int i = 0; i < k; i++) {
        int count = 0;
        for (int j = 0; j < k; j++) {
            if (a[i] == a[j]) {
                count++;
            }
        }
        if (count == 1) {
            cout << a[i] << " ";
        }
    }
    cout << endl;
    return 0;
}
