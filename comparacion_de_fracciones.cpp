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
        // Normalizamos el signo para que el denominador siempre sea positivo
        if (d < 0) {
            n = -n;
            d = -d;
        }
        numerador = n;
        denominador = d;
    }

    bool operator==(const Fraccion& f) const {
        return (long long)numerador * f.denominador == (long long)f.numerador * denominador;
    }

    bool operator<(const Fraccion& f) const {
        return (long long)numerador * f.denominador < (long long)f.numerador * denominador;
    }
};

int main() {
    try {
        Fraccion f1(1, 2), f2(2, 4), f3(3, 4);

        cout << "1/2 == 2/4 ? " << (f1 == f2 ? "Si (equivalentes)" : "No") << endl;
        cout << "1/2 < 3/4 ? "  << (f1 < f3 ? "Si" : "No") << endl;
        cout << "3/4 < 1/2 ? "  << (f3 < f1 ? "Si" : "No") << endl;
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
