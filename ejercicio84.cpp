#include <iostream>
#include <vector>
using namespace std;

int busquedaBinariaRec(const vector<int>& a, int izq, int der, int objetivo) {
    if (izq > der) return -1;
    int mid = izq + (der - izq) / 2;
    if (a[mid] == objetivo) return mid;
    if (a[mid] > objetivo)
        return busquedaBinariaRec(a, izq, mid - 1, objetivo);
    return busquedaBinariaRec(a, mid + 1, der, objetivo);
}

int main() {
    int n, objetivo;
    cout << "Cantidad de elementos (orden ascendente): ";
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << "Valor a buscar: ";
    cin >> objetivo;

    int pos = busquedaBinariaRec(a, 0, n - 1, objetivo);
    if (pos != -1)
        cout << "Encontrado en la posicion (indice): " << pos << endl;
    else
        cout << "Elemento no encontrado." << endl;
    return 0;
}
