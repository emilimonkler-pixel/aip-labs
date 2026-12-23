#include <iostream>
using namespace std;

int main() {
    int n, m;
    cout << "Vvedite kolichestvo strok i stolbcov: ";
    cin >> n >> m;

    char a[50][50];
    cout << "Vvedite simvoly (v kazhdoy stroke odna bukva 'n'):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        int pos = -1;
        for (int j = 0; j < m; j++) {
            if (a[i][j] == 'n') {
                pos = j;
                break;
            }
        }
        int right_count = m - 1 - pos;
        cout << "V stroke " << i + 1 << " sprava ot 'n' simvolov: " << right_count << endl;
    }

    return 0;
}
