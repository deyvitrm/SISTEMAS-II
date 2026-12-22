#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

int main() {
    vector<int> numeros = {10, 20, 30, 40, 50};
    int posicion;

    cout << "Ingrese la posicion a consultar (0 - 4): ";
    cin >> posicion;

    try {
        if (posicion < 0 || posicion >= (int)numeros.size()) {
            throw out_of_range("Posicion fuera de rango. Debe estar entre 0 y 4.");
        }
        cout << "Elemento en la posicion " << posicion << ": " << numeros[posicion] << endl;
    } catch (const out_of_range& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
