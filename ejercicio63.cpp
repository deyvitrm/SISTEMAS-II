#include <iostream>
#include <vector>
using namespace std;

int main() {
    int f, c;
    cout << "Ingrese filas y columnas: ";
    cin >> f >> c;
    vector<vector<int>> A(f, vector<int>(c)), B(f, vector<int>(c)), R(f, vector<int>(c));

    cout << "Ingrese elementos de la matriz A:\n";
    for (int i = 0; i < f; i++)
        for (int j = 0; j < c; j++) cin >> A[i][j];

    cout << "Ingrese elementos de la matriz B:\n";
    for (int i = 0; i < f; i++)
        for (int j = 0; j < c; j++) cin >> B[i][j];

    cout << "\nMatriz Resta (A - B):\n";
    for (int i = 0; i < f; i++) {
        for (int j = 0; j < c; j++) {
            R[i][j] = A[i][j] - B[i][j];
            cout << R[i][j] << "\t";
        }
        cout << endl;
    }
    return 0;
}
