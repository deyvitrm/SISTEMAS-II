#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, objetivo;
    cout << "Cantidad de elementos (ingrese en orden ascendente): ";
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << "Valor a buscar: ";
    cin >> objetivo;

    int izq = 0, der = n - 1, pos = -1;
    while (izq <= der) {
        int mid = izq + (der - izq) / 2;
        if (a[mid] == objetivo) {
            pos = mid;
            break;
        } else if (a[mid] < objetivo) {
            izq = mid + 1;
        } else {
            der = mid - 1;
        }
    }

    if (pos != -1)
        cout << "Encontrado en la posicion (indice): " << pos << endl;
    else
        cout << "Elemento no encontrado." << endl;
    return 0;
}
