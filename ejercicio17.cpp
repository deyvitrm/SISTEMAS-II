#include <iostream>
using namespace std;

int main() {
    double a, b;
    char op;
    cout << "Ingrese operacion (ejemplo: 8 + 4): ";
    cin >> a >> op >> b;
    switch (op) {
        case '+': cout << "Resultado: " << (a + b) << endl; break;
        case '-': cout << "Resultado: " << (a - b) << endl; break;
        case '*': cout << "Resultado: " << (a * b) << endl; break;
        case '/':
            if (b != 0) cout << "Resultado: " << (a / b) << endl;
            else cout << "Error: Division entre cero." << endl;
            break;
        default: cout << "Operador no valido." << endl;
    }
    return 0;
}
