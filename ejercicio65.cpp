#include <iostream>
#include <vector>
using namespace std;

int main() {
    int f, c;
    cout << "Ingrese filas y columnas: ";
    cin >> f >> c;
    vector<vector<int>> A(f, vector<int>(c)), T(c, vector<int>(f));

    cout << "Ingrese elementos de la matriz:\n";
    for (int i = 0; i < f; i++) {
        for (int j = 0; j < c; j++) {
            cin >> A[i][j];
            T[j][i] = A[i][j];
        }
    }

    cout << "\nMatriz Transpuesta:\n";
    for (int i = 0; i < c; i++) {
        for (int j = 0; j < f; j++) {
            cout << T[i][j] << "\t";
        }
        cout << endl;
    }
    return 0;
}
