#include <iostream>
using namespace std;

bool esPrimo(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    int n;
    cout << "Ingrese un numero entero: ";
    cin >> n;
    cout << (esPrimo(n) ? "Es primo." : "No es primo.") << endl;
    return 0;
}
