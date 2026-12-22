#include <iostream>
using namespace std;

int main() {
    double l1, l2, l3;
    cout << "Ingrese los tres lados del triangulo: ";
    cin >> l1 >> l2 >> l3;
    if (l1 > 0 && l2 > 0 && l3 > 0 && l1 + l2 > l3 && l1 + l3 > l2 && l2 + l3 > l1) {
        if (l1 == l2 && l2 == l3)
            cout << "Triangulo Equilatero." << endl;
        else if (l1 == l2 || l1 == l3 || l2 == l3)
            cout << "Triangulo Isosceles." << endl;
        else
            cout << "Triangulo Escaleno." << endl;
    } else {
        cout << "Los lados no forman un triangulo valido." << endl;
    }
    return 0;
}
