#include <iostream>
#include <vector>
using namespace std;

int main() {
    int m, n;
    cout << "Ingrese numero de filas (M) y columnas (N): ";
    cin >> m >> n;
    vector<vector<int>> mat(m, vector<int>(n));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << "Elemento [" << i << "][" << j << "]: ";
            cin >> mat[i][j];
        }
    }

    cout << "\nMatriz registrada:\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << mat[i][j] << "\t";
        }
        cout << endl;
    }
    return 0;
}
