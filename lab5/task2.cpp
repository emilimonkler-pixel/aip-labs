#include <iostream>
using namespace std;

int Akkerman_R(int m, int n) {
    if (m == 0) return n + 1;
    if (m > 0 && n == 0) return Akkerman_R(m - 1, 1);
    return Akkerman_R(m - 1, Akkerman_R(m, n - 1));
}

int Akkerman(int m, int n) {
    int st[10000];
    int top = 0;
    st[top] = m;

    while (top >= 0) {
        m = st[top];
        top--;
        if (m == 0) {
            n = n + 1;
        } else if (n == 0) {
            top++;
            st[top] = m - 1;
            n = 1;
        } else {
            top++;
            st[top] = m - 1;
            top++;
            st[top] = m;
            n = n - 1;
        }
    }
    return n;
}

int main() {
    int m, n;
    cout << "Vvedite m i n (naprimer 2 3): ";
    cin >> m >> n;

    int res_r = Akkerman_R(m, n);
    int res_s = Akkerman(m, n);

    cout << "Recurs = " << res_r << endl;
    cout << "Simple = " << res_s << endl;

    if (res_r == res_s) {
        cout << "Rezultaty sovpadayut" << endl;
    }

    return 0;
}
