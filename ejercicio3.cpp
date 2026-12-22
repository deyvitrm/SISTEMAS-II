#include <iostream>
using namespace std;

int main() {
    int a, b;
    cout << "Ingrese el dividendo y el divisor (enteros): ";
    cin >> a >> b;
    if (b != 0) {
        cout << "Cociente: " << (a / b) << endl;
        cout << "Residuo: " << (a % b) << endl;
    } else {
        cout << "Error: Division entre cero no permitida." << endl;
    }
    return 0;
}
