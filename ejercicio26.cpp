#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n, contador = 0;
    cout << "Ingrese un numero entero: ";
    cin >> n;
    int temp = abs(n);
    if (temp == 0) {
        contador = 1;
    } else {
        while (temp > 0) {
            temp /= 10;
            contador++;
        }
    }
    cout << "Cantidad de digitos: " << contador << endl;
    return 0;
}
