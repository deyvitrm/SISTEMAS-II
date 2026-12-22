#include <iostream>
#include <stdexcept>
using namespace std;

int main() {
    double a, b;

    cout << "Ingrese el dividendo: ";
    cin >> a;
    cout << "Ingrese el divisor: ";
    cin >> b;

    try {
        if (b == 0) {
            throw runtime_error("No se puede dividir entre cero.");
        }
        cout << "Resultado: " << (a / b) << endl;
    } catch (const runtime_error& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
