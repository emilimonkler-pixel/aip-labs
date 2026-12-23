#include <iostream>
using namespace std;

int main() {
    int n, m;
    cout << "Vvedite razmery matricy n i m: ";
    cin >> n >> m;

    int* a = new int[n * m];

    cout << "Vvedite elementy matricy:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i * m + j];
        }
    }

    for (int j = 0; j < m; j++) {
        for (int i = 0; i < n - 1; i++) {
            if (a[i * m + j] < 0) {
                for (int k = i + 1; k < n; k++) {
                    if (a[k * m + j] < 0 && a[i * m + j] > a[k * m + j]) {
                        int tmp = a[i * m + j];
                        a[i * m + j] = a[k * m + j];
                        a[k * m + j] = tmp;
                    }
                }
            }
        }
    }

    cout << "\nResultat:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << a[i * m + j] << "\t";
        }
        cout << endl;
    }

    delete[] a;
    return 0;
}
