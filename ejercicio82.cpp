#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, objetivo;
    cout << "Cantidad de elementos: ";
    cin >> n;
    vector<int> a(n), posiciones;
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << "Valor a buscar: ";
    cin >> objetivo;

    for (int i = 0; i < n; i++) {
        if (a[i] == objetivo) posiciones.push_back(i);
    }

    if (!posiciones.empty()) {
        cout << "Encontrado en las posiciones (indices): ";
        for (int p : posiciones) cout << p << " ";
        cout << endl;
    } else {
        cout << "Valor no encontrado." << endl;
    }
    return 0;
}
