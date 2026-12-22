#include <iostream>
using namespace std;

double potencia(double base, int exp) {
    if (exp == 0) return 1.0;
    if (exp < 0) return 1.0 / potencia(base, -exp);
    return base * potencia(base, exp - 1);
}

int main() {
    double base;
    int exp;
    cout << "Ingrese la base y el exponente entero: ";
    cin >> base >> exp;
    cout << "Resultado: " << potencia(base, exp) << endl;
    return 0;
}
