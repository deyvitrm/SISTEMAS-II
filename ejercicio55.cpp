#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, pos = 0, neg = 0, ceros = 0;
    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        if (arr[i] > 0) pos++;
        else if (arr[i] < 0) neg++;
        else ceros++;
    }
    cout << "Positivos: " << pos << "\nNegativos: " << neg << "\nCeros: " << ceros << endl;
    return 0;
}
