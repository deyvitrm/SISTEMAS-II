#include <iostream>
using namespace std;

int main() {
    double importe, descuento = 0.0;
    cout << "Ingrese el importe de la compra: ";
    cin >> importe;
    if (importe >= 500)
        descuento = importe * 0.15;
    else if (importe >= 200)
        descuento = importe * 0.10;
    else if (importe >= 100)
        descuento = importe * 0.05;
    cout << "Descuento aplicado: " << descuento << endl;
    cout << "Total a pagar: " << (importe - descuento) << endl;
    return 0;
}
