#include <iostream>
using namespace std;

int main() {
    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;

    cout << "Elementos del arreglo: ";
    for (int* ptr = arr; ptr < arr + n; ptr++) {
        cout << *ptr << " ";
    }
    cout << endl;
    return 0;
}
