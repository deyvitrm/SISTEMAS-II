#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, suma = 0;
    cout << "Ingrese el orden N de la matriz cuadrada: ";
    cin >> n;
    vector<vector<int>> A(n, vector<int>(n));

    cout << "Ingrese elementos de la matriz:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
            if (i + j == n - 1) suma += A[i][j];
        }
    }
    cout << "Suma de la diagonal secundaria: " << suma << endl;
    return 0;
}
