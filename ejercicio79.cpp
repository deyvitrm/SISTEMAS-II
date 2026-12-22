#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

struct Estudiante {
    string codigo;
    string apellido;
    double nota;
};

int main() {
    int n;
    cout << "Cantidad de estudiantes: ";
    cin >> n;
    vector<Estudiante> lista(n);

    for (int i = 0; i < n; i++) {
        cout << "Estudiante " << i + 1 << " (codigo apellido nota): ";
        cin >> lista[i].codigo >> lista[i].apellido >> lista[i].nota;
    }

    sort(lista.begin(), lista.end(), [](const Estudiante& a, const Estudiante& b) {
        if (a.apellido != b.apellido) return a.apellido < b.apellido;
        if (a.nota != b.nota) return a.nota > b.nota;
        return a.codigo < b.codigo;
    });

    cout << "\nLista ordenada:\n";
    for (const auto& e : lista) {
        cout << e.apellido << " | Nota: " << e.nota << " | Codigo: " << e.codigo << endl;
    }
    return 0;
}
