#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));
    int a, b;
    cout << "Vvedite razmery matricy a i b: ";
    cin >> a >> b;

    int A[50][50], B[50][50];

    cout << "Ishodnaya matrica A:" << endl;
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            A[i][j] = rand() % 50 + 1;
            cout << A[i][j] << "\t";
        }
        cout << endl;
    }

    int diag_len = (a < b) ? a : b;
    int min_val = A[0][0];
    int min_row = 0;

    for (int i = 1; i < diag_len; i++) {
        if (A[i][i] < min_val) {
            min_val = A[i][i];
            min_row = i;
        }
    }

    int bi = 0;
    for (int i = 0; i < a; i++) {
        if (i == min_row) continue;
        for (int j = 0; j < b; j++) {
            B[bi][j] = A[i][j];
        }
        bi++;
    }

    cout << "\nUdalyaem stroku " << min_row + 1 << " (min na diagonali = " << min_val << ")" << endl;
    cout << "Novaya matrica B:" << endl;
    for (int i = 0; i < a - 1; i++) {
        for (int j = 0; j < b; j++) {
            cout << B[i][j] << "\t";
        }
        cout << endl;
    }

    return 0;
}
