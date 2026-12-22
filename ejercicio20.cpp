#include <iostream>
using namespace std;

int main() {
    double saldo = 1000.0, monto;
    cout << "Saldo disponible: " << saldo << endl;
    cout << "Ingrese el monto a retirar: ";
    cin >> monto;
    if (monto <= 0) {
        cout << "El monto debe ser mayor a cero." << endl;
    } else if (monto > saldo) {
        cout << "Saldo insuficiente." << endl;
    } else {
        saldo -= monto;
        cout << "Retiro exitoso. Nuevo saldo: " << saldo << endl;
    }
    return 0;
}
