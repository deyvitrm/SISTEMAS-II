#include <iostream>
#include <cmath>
using namespace std;

class Persona {
private:
    int anios, meses, dias;

    int aDiasTotales() const {
        return anios * 360 + meses * 30 + dias;
    }

    static Persona desdeDias(int totalDias) {
        if (totalDias < 0) totalDias = abs(totalDias);
        int a = totalDias / 360;
        totalDias %= 360;
        int m = totalDias / 30;
        int d = totalDias % 30;
        return Persona(a, m, d);
    }

public:
    Persona(int a = 0, int m = 0, int d = 0) : anios(a), meses(m), dias(d) {}

    Persona operator+(const Persona& p) const {
        return desdeDias(aDiasTotales() + p.aDiasTotales());
    }

    Persona operator-(const Persona& p) const {
        return desdeDias(aDiasTotales() - p.aDiasTotales());
    }

    bool operator==(const Persona& p) const {
        return aDiasTotales() == p.aDiasTotales();
    }

    void mostrar() const {
        cout << anios << " anios, " << meses << " meses, " << dias << " dias" << endl;
    }
};

int main() {
    Persona p1(20, 8, 15);
    Persona p2(19, 10, 20);

    Persona suma = p1 + p2;
    Persona diferencia = p1 - p2;

    cout << "Persona 1: "; p1.mostrar();
    cout << "Persona 2: "; p2.mostrar();
    cout << "Suma de edades: "; suma.mostrar();
    cout << "Diferencia de edades: "; diferencia.mostrar();
    cout << "Tienen la misma edad? " << (p1 == p2 ? "Si" : "No") << endl;

    return 0;
}
