#include <iostream>
#include <string>
using namespace std;

struct Estudiante {
    string codigo;
    string nombre;
    double nota;
};

int main() {
    int n;
    cout << "Cantidad de estudiantes a registrar: ";
    cin >> n;

    Estudiante* grupo = new Estudiante[n];

    for (int i = 0; i < n; i++) {
        Estudiante* ptr = grupo + i;
        cout << "\nEstudiante " << i + 1 << ":\n";
        cout << "Codigo: ";
        cin >> ptr->codigo;
        cin.ignore();
        cout << "Nombre completo: ";
        getline(cin, ptr->nombre);
        cout << "Nota: ";
        cin >> ptr->nota;
    }

    cout << "\n--- Registro de Estudiantes ---\n";
    for (int i = 0; i < n; i++) {
        Estudiante* ptr = grupo + i;
        cout << ptr->codigo << " | " << ptr->nombre << " | Nota: " << ptr->nota << endl;
    }

    delete[] grupo;
    return 0;
}
