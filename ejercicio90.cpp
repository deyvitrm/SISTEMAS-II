#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Estudiante {
    string codigo;
    string nombre;
    double nota;
};

int main() {
    int n, opcion;
    cout << "Cantidad de estudiantes: ";
    cin >> n;
    vector<Estudiante> lista(n);

    for (int i = 0; i < n; i++) {
        cout << "Estudiante " << i + 1 << " (codigo nombre nota): ";
        cin >> lista[i].codigo >> lista[i].nombre >> lista[i].nota;
    }

    cout << "\nBuscar por: 1) Codigo  2) Nombre  3) Nota: ";
    cin >> opcion;

    bool encontrado = false;
    if (opcion == 1) {
        string cod;
        cout << "Ingrese codigo: "; cin >> cod;
        for (const auto& e : lista) {
            if (e.codigo == cod) {
                cout << e.codigo << " | " << e.nombre << " | Nota: " << e.nota << endl;
                encontrado = true;
            }
        }
    } else if (opcion == 2) {
        string nom;
        cout << "Ingrese nombre: "; cin >> nom;
        for (const auto& e : lista) {
            if (e.nombre == nom) {
                cout << e.codigo << " | " << e.nombre << " | Nota: " << e.nota << endl;
                encontrado = true;
            }
        }
    } else if (opcion == 3) {
        double nota;
        cout << "Ingrese nota: "; cin >> nota;
        for (const auto& e : lista) {
            if (e.nota == nota) {
                cout << e.codigo << " | " << e.nombre << " | Nota: " << e.nota << endl;
                encontrado = true;
            }
        }
    }

    if (!encontrado) cout << "No se encontraron coincidencias." << endl;
    return 0;
}
