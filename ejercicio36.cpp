#include <iostream>
using namespace std;

int main() {
    int n, suma = 0;
    cout << "Ingrese un numero entero positivo: ";
    cin >> n;
    for (int i = 1; i <= n / 2; i++) {
        if (n % i == 0) suma += i;
    }
    if (suma == n && n > 0)
        cout << n << " es un numero perfecto." << endl;
    else
        cout << n << " no es un numero perfecto." << endl;
    return 0;
}
