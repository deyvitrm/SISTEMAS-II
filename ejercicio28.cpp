#include <iostream>
using namespace std;

int main() {
    int n, original, invertido = 0;
    cout << "Ingrese un numero entero positivo: ";
    cin >> n;
    original = n;
    while (n > 0) {
        invertido = invertido * 10 + (n % 10);
        n /= 10;
    }
    if (original == invertido && original >= 0)
        cout << original << " es un numero capicua." << endl;
    else
        cout << original << " no es un numero capicua." << endl;
    return 0;
}
