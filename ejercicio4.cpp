#include <iostream>
using namespace std;

int main() {
    double n1, n2, n3, n4;
    cout << "Ingrese las cuatro notas: ";
    cin >> n1 >> n2 >> n3 >> n4;
    double promedio = (n1 + n2 + n3 + n4) / 4.0;
    cout << "El promedio final es: " << promedio << endl;
    return 0;
}
