#include <iostream>
#include <stdexcept>
using namespace std;

class Fraccion {
public:
    int numerador, denominador;

    Fraccion(int n, int d) {
        if (d == 0) {
            throw invalid_argument("El denominador no puede ser cero.");
        }
        numerador = n;
        denominador = d;
    }

    Fraccion operator+(const Fraccion& f) const {
        return Fraccion(numerador * f.denominador + f.numerador * denominador,
                        denominador * f.denominador);
    }

    Fraccion operator-(const Fraccion& f) const {
        return Fraccion(numerador * f.denominador - f.numerador * denominador,
                        denominador * f.denominador);
    }

    Fraccion operator/(const Fraccion& f) const {
        if (f.numerador == 0) {
            throw invalid_argument("No se puede dividir entre una fraccion con numerador cero.");
        }
        return Fraccion(numerador * f.denominador,
                        denominador * f.numerador);
    }

    void mostrar() const {
        cout << numerador << "/" << denominador << endl;
    }
};

int main() {
    try {
        Fraccion f1(2, 3), f2(3, 4);

        Fraccion suma = f1 + f2;
        Fraccion resta = f1 - f2;
        Fraccion division = f1 / f2;

        cout << "Suma: ";     suma.mostrar();
        cout << "Resta: ";    resta.mostrar();
        cout << "Division: "; division.mostrar();
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
