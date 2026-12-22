#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, suma = 0;
    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        suma += arr[i];
    }
    cout << "La suma de los elementos es: " << suma << endl;
    return 0;
}
