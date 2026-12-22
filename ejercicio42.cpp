#include <iostream>
using namespace std;

bool esPar(int n) {
    return n % 2 == 0;
}

int main() {
    int n;
    cout << "Ingrese un numero entero: ";
    cin >> n;
    cout << (esPar(n) ? "El numero es par." : "El numero es impar.") << endl;
    return 0;
}
