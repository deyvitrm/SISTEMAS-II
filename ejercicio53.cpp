#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    double suma = 0.0;
    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;
    if (n <= 0) {
        cout << "El arreglo debe tener al menos un elemento." << endl;
        return 0;
    }
    vector<double> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        suma += arr[i];
    }
    cout << "El promedio es: " << (suma / n) << endl;
    return 0;
}
