#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    bool esIdentidad = true;
    cout << "Ingrese el orden N de la matriz cuadrada: ";
    cin >> n;
    vector<vector<int>> A(n, vector<int>(n));

    cout << "Ingrese elementos de la matriz:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
            if ((i == j && A[i][j] != 1) || (i != j && A[i][j] != 0)) {
                esIdentidad = false;
            }
        }
    }
    cout << (esIdentidad ? "Es una matriz identidad." : "No es una matriz identidad.") << endl;
    return 0;
}
