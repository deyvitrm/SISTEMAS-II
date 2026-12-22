#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Ingrese un numero entero mayor a 1: ";
    cin >> n;
    cout << "Factores primos: ";
    for (int d = 2; d * d <= n; d++) {
        while (n % d == 0) {
            cout << d << " ";
            n /= d;
        }
    }
    if (n > 1) cout << n;
    cout << endl;
    return 0;
}
