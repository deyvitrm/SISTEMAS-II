#include <iostream>
using namespace std;

int main() {
    int a, b, aux;
    cout << "Ingrese el valor de A y B: ";
    cin >> a >> b;
    aux = a;
    a = b;
    b = aux;
    cout << "Valores intercambiados -> A: " << a << ", B: " << b << endl;
    return 0;
}
