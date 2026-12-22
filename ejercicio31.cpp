#include <iostream>
using namespace std;

int main() {
    int n;
    bool esPrimo = true;
    cout << "Ingrese un numero entero: ";
    cin >> n;
    if (n < 2) {
        esPrimo = false;
    } else {
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) {
                esPrimo = false;
                break;
            }
        }
    }
    cout << n << (esPrimo ? " es primo." : " no es primo.") << endl;
    return 0;
}
