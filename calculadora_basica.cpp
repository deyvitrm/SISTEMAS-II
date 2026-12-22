#include <iostream>
#include <stdexcept>
using namespace std;

int main() {
    double a, b;
    char op;

    cout << "Ingrese el primer numero: ";
    cin >> a;
    cout << "Ingrese la operacion (+, -, *, /): ";
    cin >> op;
    cout << "Ingrese el segundo numero: ";
    cin >> b;

    try {
        double resultado;

        switch (op) {
            case '+':
                resultado = a + b;
                break;
            case '-':
                resultado = a - b;
                break;
            case '*':
                resultado = a * b;
                break;
            case '/':
                if (b == 0) {
                    throw runtime_error("No se puede dividir entre cero.");
                }
                resultado = a / b;
                break;
            default:
                throw invalid_argument("Operacion invalida. Use +, -, * o /.");
        }

        cout << "Resultado: " << resultado << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
