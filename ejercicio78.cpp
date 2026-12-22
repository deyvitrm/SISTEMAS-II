#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int bubbleSort(vector<int> a) {
    int comp = 0, n = a.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            comp++;
            if (a[j] > a[j + 1]) swap(a[j], a[j + 1]);
        }
    return comp;
}

int selectionSort(vector<int> a) {
    int comp = 0, n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comp++;
            if (a[j] < a[minIdx]) minIdx = j;
        }
        swap(a[i], a[minIdx]);
    }
    return comp;
}

int insertionSort(vector<int> a) {
    int comp = 0, n = a.size();
    for (int i = 1; i < n; i++) {
        int clave = a[i], j = i - 1;
        while (j >= 0) {
            comp++;
            if (a[j] > clave) {
                a[j + 1] = a[j];
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = clave;
    }
    return comp;
}

int main() {
    int n;
    cout << "Cantidad de elementos: ";
    cin >> n;
    vector<int> base(n);
    for (int i = 0; i < n; i++) cin >> base[i];

    cout << "Comparaciones en Bubble Sort:    " << bubbleSort(base) << endl;
    cout << "Comparaciones en Selection Sort: " << selectionSort(base) << endl;
    cout << "Comparaciones en Insertion Sort: " << insertionSort(base) << endl;
    return 0;
}
