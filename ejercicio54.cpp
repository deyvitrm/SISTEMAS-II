#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;
    if (n <= 0) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    int mayor = arr[0], menor = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > mayor) mayor = arr[i];
        if (arr[i] < menor) menor = arr[i];
    }
    cout << "Mayor: " << mayor << "\nMenor: " << menor << endl;
    return 0;
}
