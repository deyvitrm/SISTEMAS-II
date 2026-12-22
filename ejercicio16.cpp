#include <iostream>
using namespace std;

int main() {
    double nota;
    cout << "Ingrese una nota (0 - 20): ";
    cin >> nota;
    if (nota < 0 || nota > 20)
        cout << "Nota fuera de rango." << endl;
    else if (nota < 11)
        cout << "Desaprobado" << endl;
    else if (nota < 14)
        cout << "Regular" << endl;
    else if (nota < 18)
        cout << "Bueno" << endl;
    else
        cout << "Excelente" << endl;
    return 0;
}
