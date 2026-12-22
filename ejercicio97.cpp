#include <iostream>
using namespace std;

int main() {
    int n, nuevoN;
    cout << "Tamano inicial: ";
    cin >> n;

    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        cout << "Elemento [" << i << "]: ";
        cin >> arr[i];
    }

    cout << "Nuevo tamano (mayor a " << n << "): ";
    cin >> nuevoN;

    int* nuevoArr = new int[nuevoN];
    for (int i = 0; i < n; i++) nuevoArr[i] = arr[i];
    delete[] arr;
    arr = nuevoArr;

    for (int i = n; i < nuevoN; i++) {
        cout << "Nuevo elemento [" << i << "]: ";
        cin >> arr[i];
    }

    cout << "Arreglo redimensionado: ";
    for (int i = 0; i < nuevoN; i++) cout << arr[i] << " ";
    cout << endl;

    delete[] arr;
    return 0;
}
