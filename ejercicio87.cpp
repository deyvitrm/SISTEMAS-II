#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, nuevo;
    cout << "Cantidad de elementos (orden ascendente): ";
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << "Nuevo elemento a insertar: ";
    cin >> nuevo;

    int pos = 0;
    while (pos < n && a[pos] < nuevo) pos++;
    a.insert(a.begin() + pos, nuevo);

    cout << "Arreglo actualizado: ";
    for (int x : a) cout << x << " ";
    cout << endl;
    return 0;
}
