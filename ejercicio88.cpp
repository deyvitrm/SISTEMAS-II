#include <iostream>
#include <vector>
using namespace std;

int main() {
    int f, c, objetivo;
    cout << "Filas y columnas: ";
    cin >> f >> c;
    vector<vector<int>> m(f, vector<int>(c));

    cout << "Ingrese elementos de la matriz:\n";
    for (int i = 0; i < f; i++)
        for (int j = 0; j < c; j++) cin >> m[i][j];

    cout << "Valor a buscar: ";
    cin >> objetivo;

    bool encontrado = false;
    for (int i = 0; i < f && !encontrado; i++) {
        for (int j = 0; j < c; j++) {
            if (m[i][j] == objetivo) {
                cout << "Encontrado en fila " << i << ", columna " << j << endl;
                encontrado = true;
                break;
            }
        }
    }
    if (!encontrado) cout << "Valor no encontrado en la matriz." << endl;
    return 0;
}
