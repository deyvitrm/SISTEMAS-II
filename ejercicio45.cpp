#include <iostream>
using namespace std;

int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    int n;
    cout << "Ingrese la posicion N (desde 0): ";
    cin >> n;
    if (n < 0)
        cout << "Ingrese un numero no negativo." << endl;
    else
        cout << "El termino " << n << " de Fibonacci es: " << fibonacci(n) << endl;
    return 0;
}
