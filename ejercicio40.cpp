#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n, original, temp, digitos = 0, suma = 0;
    cout << "Ingrese un numero entero positivo: ";
    cin >> n;
    original = temp = n;
    if (temp == 0) digitos = 1;
    while (temp > 0) {
        temp /= 10;
        digitos++;
    }
    temp = n;
    while (temp > 0) {
        int d = temp % 10;
        suma += static_cast<int>(round(pow(d, digitos)));
        temp /= 10;
    }
    if (suma == original)
        cout << original << " es un numero de Armstrong." << endl;
    else
        cout << original << " no es un numero de Armstrong." << endl;
    return 0;
}
