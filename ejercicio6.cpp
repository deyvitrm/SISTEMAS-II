#include <iostream>
using namespace std;

int main() {
    double base, altura;
    cout << "Ingrese la base y la altura del triangulo: ";
    cin >> base >> altura;
    double area = (base * altura) / 2.0;
    cout << "El area del triangulo es: " << area << endl;
    return 0;
}
