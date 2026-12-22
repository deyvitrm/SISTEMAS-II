#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a, b;
    cout << "Ingrese dos numeros enteros: ";
    cin >> a >> b;
    if (a > b) swap(a, b);
    cout << "Numeros pares entre " << a << " y " << b << ": ";
    for (int i = a; i <= b; i++) {
        if (i % 2 == 0) cout << i << " ";
    }
    cout << endl;
    return 0;
}
