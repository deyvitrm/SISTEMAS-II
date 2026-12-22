#include <iostream>
#include <vector>
using namespace std;

int main() {
    int f, c;
    double escalar;
    cout << "Ingrese filas y columnas: ";
    cin >> f >> c;
    vector<vector<double>> A(f, vector<double>(c));

    cout << "Ingrese elementos de la matriz:\n";
    for (int i = 0; i < f; i++)
        for (int j = 0; j < c; j++) cin >> A[i][j];

    cout << "Ingrese el escalar: ";
    cin >> escalar;

    cout << "\nMatriz resultante:\n";
    for (int i = 0; i < f; i++) {
        for (int j = 0; j < c; j++) {
            cout << (A[i][j] * escalar) << "\t";
        }
        cout << endl;
    }
    return 0;
}
