#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n;
    cout << "Ingrese un numero entero: ";
    cin >> n;
    cout << "El ultimo digito es: " << abs(n % 10) << endl;
    return 0;
}
