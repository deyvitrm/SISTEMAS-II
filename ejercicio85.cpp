#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, objetivo;
    cout << "Cantidad de elementos (orden ascendente, puede haber repetidos): ";
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << "Valor a buscar: ";
    cin >> objetivo;

    int izq = 0, der = n - 1, res = -1;
    while (izq <= der) {
        int mid = izq + (der - izq) / 2;
        if (a[mid] == objetivo) {
            res = mid;
            der = mid - 1;
        } else if (a[mid] < objetivo) {
            izq = mid + 1;
        } else {
            der = mid - 1;
        }
    }

    if (res != -1)
        cout << "Primera aparicion en el indice: " << res << endl;
    else
        cout << "Elemento no encontrado." << endl;
    return 0;
}
