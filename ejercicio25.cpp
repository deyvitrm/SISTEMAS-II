#include <iostream>
using namespace std;

int main() {
    int n;
    unsigned long long factorial = 1;
    cout << "Ingrese un numero entero no negativo: ";
    cin >> n;
    if (n < 0) {
        cout << "No existe factorial de un numero negativo." << endl;
    } else {
        for (int i = 1; i <= n; i++) {
            factorial *= i;
        }
        cout << "El factorial de " << n << " es: " << factorial << endl;
    }
    return 0;
}
