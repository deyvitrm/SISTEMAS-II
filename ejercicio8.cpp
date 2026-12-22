#include <iostream>
using namespace std;

int main() {
    int a, b;
    cout << "Ingrese el valor de A y B: ";
    cin >> a >> b;
    a = a + b;
    b = a - b;
    a = a - b;
    cout << "Valores intercambiados -> A: " << a << ", B: " << b << endl;
    return 0;
}
