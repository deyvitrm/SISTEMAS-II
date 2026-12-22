#include <iostream>
#include <vector>
#include <map>
using namespace std;

int main() {
    int n;
    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;
    vector<int> arr(n);
    map<int, int> frecuencia;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        frecuencia[arr[i]]++;
    }
    cout << "Frecuencia de cada elemento:" << endl;
    for (const auto& par : frecuencia) {
        cout << par.first << " aparece " << par.second << " vez/veces." << endl;
    }
    return 0;
}
