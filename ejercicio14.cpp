#include <iostream>
using namespace std;

int main() {
    double a, b, c, mayor;
    cout << "Ingrese tres numeros: ";
    cin >> a >> b >> c;
    mayor = a;
    if (b > mayor) mayor = b;
    if (c > mayor) mayor = c;
    cout << "El mayor es: " << mayor << endl;
    return 0;
}
