#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

bool isPrime(int x) {
    if (x <= 1) return false;
    for (int i = 2; i * i <= x; i++) {
        if (x % i == 0) return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    srand(time(0));
    int n;

    if (argc >= 2) {
        n = atoi(argv[1]);
    } else {
        cout << "Vvedite razmer massiva n: ";
        cin >> n;
    }

    int c[100];
    int count = 0;

    cout << "Massiv C: ";
    for (int i = 0; i < n; i++) {
        c[i] = rand() % 50 + 1;
        cout << c[i] << " ";
        if (isPrime(c[i])) {
            count++;
        }
    }

    cout << "\nKolichestvo prostyh chisel: " << count << endl;
    return 0;
}
