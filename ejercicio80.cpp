#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cout << "Cantidad de estudiantes (N): ";
    cin >> n;
    vector<double> notas(n);
    for (int i = 0; i < n; i++) {
        cout << "Nota " << i + 1 << ": ";
        cin >> notas[i];
    }

    sort(notas.begin(), notas.end(), greater<double>());

    int limite = min(10, n);
    cout << "\nLas " << limite << " mejores calificaciones:\n";
    for (int i = 0; i < limite; i++) {
        cout << (i + 1) << ". " << notas[i] << endl;
    }
    return 0;
}
