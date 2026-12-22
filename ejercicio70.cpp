#include <iostream>
#include <vector>
using namespace std;

int main() {
    int f1, c1, f2, c2;
    cout << "Dimensiones de A (filas columnas): ";
    cin >> f1 >> c1;
    cout << "Dimensiones de B (filas columnas): ";
    cin >> f2 >> c2;

    if (c1 != f2) {
        cout << "Error: Las columnas de A deben coincidir con las filas de B." << endl;
        return 0;
    }

    vector<vector<int>> A(f1, vector<int>(c1)), B(f2, vector<int>(c2)), R(f1, vector<int>(c2, 0));

    cout << "Ingrese matriz A:\n";
    for (int i = 0; i < f1; i++)
        for (int j = 0; j < c1; j++) cin >> A[i][j];

    cout << "Ingrese matriz B:\n";
    for (int i = 0; i < f2; i++)
        for (int j = 0; j < c2; j++) cin >> B[i][j];

    for (int i = 0; i < f1; i++) {
        for (int j = 0; j < c2; j++) {
            for (int k = 0; k < c1; k++) {
                R[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    cout << "\nMatriz Producto (A x B):\n";
    for (int i = 0; i < f1; i++) {
        for (int j = 0; j < c2; j++) cout << R[i][j] << "\t";
        cout << endl;
    }
    return 0;
}
