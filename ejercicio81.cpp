#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, objetivo, pos = -1;
    cout << "Cantidad de elementos: ";
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << "Numero a buscar: ";
    cin >> objetivo;

    for (int i = 0; i < n; i++) {
        if (a[i] == objetivo) {
            pos = i;
            break;
        }
    }

    if (pos != -1)
        cout << "Encontrado en la posicion (indice): " << pos << endl;
    else
        cout << "Elemento no encontrado." << endl;
    return 0;
}
