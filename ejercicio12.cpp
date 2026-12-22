#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Ingrese un numero entero: ";
    cin >> n;
    if (n % 2 == 0)
        cout << "El numero es par." << endl;
    else
        cout << "El numero es impar." << endl;
    return 0;
}
