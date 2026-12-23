#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Vvedite n: ";
    cin >> n;

    int a[100];
    cout << "Vvedite elementy: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    bool vozr = true, neub = true, ubyv = true, nevozr = true;

    for (int i = 0; i < n - 1; i++) {
        if (a[i] >= a[i + 1]) vozr = false;
        if (a[i] > a[i + 1]) neub = false;
        if (a[i] <= a[i + 1]) ubyv = false;
        if (a[i] < a[i + 1]) nevozr = false;
    }

    if (vozr) cout << "Strogo vozrastayushchaya" << endl;
    else if (neub) cout << "Neubyvayushchaya" << endl;
    else if (ubyv) cout << "Strogo ubyvayushchaya" << endl;
    else if (nevozr) cout << "Nevozrastayushchaya" << endl;
    else cout << "Ne uporyadochena" << endl;

    return 0;
}
