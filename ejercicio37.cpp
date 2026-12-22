#include <iostream>
using namespace std;

int sumaDivisoresPropios(int n) {
    int suma = 0;
    for (int i = 1; i <= n / 2; i++) {
        if (n % i == 0) suma += i;
    }
    return suma;
}

int main() {
    int a, b;
    cout << "Ingrese dos numeros enteros positivos: ";
    cin >> a >> b;
    if (sumaDivisoresPropios(a) == b && sumaDivisoresPropios(b) == a)
        cout << a << " y " << b << " son numeros amigos." << endl;
    else
        cout << a << " y " << b << " no son numeros amigos." << endl;
    return 0;
}
