#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cout << "Cantidad de elementos: ";
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] < a[j + 1]) swap(a[j], a[j + 1]);
        }
    }

    cout << "Ordenado descendente: ";
    for (int x : a) cout << x << " ";
    cout << endl;
    return 0;
}
