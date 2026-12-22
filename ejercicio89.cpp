#include <iostream>
#include <vector>
using namespace std;

int main() {
    int f, c, objetivo;
    cout << "Filas y columnas: ";
    cin >> f >> c;
    vector<vector<int>> m(f, vector<int>(c));

    cout << "Ingrese matriz ordenada por filas y columnas:\n";
    for (int i = 0; i < f; i++)
        for (int j = 0; j < c; j++) cin >> m[i][j];

    cout << "Valor a buscar: ";
    cin >> objetivo;

    int i = 0, j = c - 1;
    bool encontrado = false;
    while (i < f && j >= 0) {
        if (m[i][j] == objetivo) {
            cout << "Encontrado en fila " << i << ", columna " << j << endl;
            encontrado = true;
            break;
        } else if (m[i][j] > objetivo) {
            j--;
        } else {
            i++;
        }
    }
    if (!encontrado) cout << "Valor no encontrado." << endl;
    return 0;
}
