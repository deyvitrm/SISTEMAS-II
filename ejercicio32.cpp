#include <iostream>
#include <algorithm>
using namespace std;

bool esPrimo(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

int main() {
    int a, b;
    cout << "Ingrese el inicio y fin del intervalo: ";
    cin >> a >> b;
    if (a > b) swap(a, b);
    cout << "Primos en el intervalo: ";
    for (int i = a; i <= b; i++) {
        if (esPrimo(i)) cout << i << " ";
    }
    cout << endl;
    return 0;
}
