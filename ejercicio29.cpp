#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Ingrese la cantidad de terminos N: ";
    cin >> n;
    long long a = 0, b = 1, sig;
    cout << "Serie Fibonacci: ";
    for (int i = 0; i < n; i++) {
        cout << a << " ";
        sig = a + b;
        a = b;
        b = sig;
    }
    cout << endl;
    return 0;
}
