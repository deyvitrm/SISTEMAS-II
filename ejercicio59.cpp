#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, k;
    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;
    vector<int> arr(n), rotado(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << "Ingrese K (posiciones a rotar a la derecha): ";
    cin >> k;
    if (n > 0) {
        k = ((k % n) + n) % n;
        for (int i = 0; i < n; i++) {
            rotado[(i + k) % n] = arr[i];
        }
    }
    cout << "Arreglo rotado: ";
    for (int x : rotado) cout << x << " ";
    cout << endl;
    return 0;
}
