#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    bool esSimetrica = true;
    cout << "Ingrese el orden N de la matriz cuadrada: ";
    cin >> n;
    vector<vector<int>> A(n, vector<int>(n));

    cout << "Ingrese elementos de la matriz:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> A[i][j];

    for (int i = 0; i < n && esSimetrica; i++) {
        for (int j = i + 1; j < n; j++) {
            if (A[i][j] != A[j][i]) {
                esSimetrica = false;
                break;
            }
        }
    }
    cout << (esSimetrica ? "Es una matriz simetrica." : "No es una matriz simetrica.") << endl;
    return 0;
}
