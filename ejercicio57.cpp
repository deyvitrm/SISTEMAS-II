#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;
    vector<int> arr(n), sinDuplicados;
    for (int i = 0; i < n; i++) cin >> arr[i];

    for (int i = 0; i < n; i++) {
        bool existe = false;
        for (int j = 0; j < (int)sinDuplicados.size(); j++) {
            if (arr[i] == sinDuplicados[j]) {
                existe = true;
                break;
            }
        }
        if (!existe) sinDuplicados.push_back(arr[i]);
    }

    cout << "Arreglo sin duplicados: ";
    for (int x : sinDuplicados) cout << x << " ";
    cout << endl;
    return 0;
}
