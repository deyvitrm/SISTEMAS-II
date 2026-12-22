#include <iostream>
using namespace std;

int main() {
    int arr[] = {5, 10, 15, 20, 25};
    int n = 5, suma = 0;

    for (int* ptr = arr; ptr < arr + n; ptr++) {
        suma += *ptr;
    }

    cout << "Suma de los elementos: " << suma << endl;
    return 0;
}
