#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int partition(vector<int>& a, int low, int high) {
    int pivote = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] < pivote) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(vector<int>& a, int low, int high) {
    if (low < high) {
        int pi = partition(a, low, high);
        quickSort(a, low, pi - 1);
        quickSort(a, pi + 1, high);
    }
}

int main() {
    int n;
    cout << "Cantidad de elementos: ";
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    if (n > 0) quickSort(a, 0, n - 1);

    cout << "Ordenado (Quick Sort): ";
    for (int x : a) cout << x << " ";
    cout << endl;
    return 0;
}
