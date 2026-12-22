#include <iostream>
#include <cmath>
using namespace std;

int mcd(int a, int b) {
    a = abs(a); b = abs(b);
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    int a, b;
    cout << "Ingrese dos numeros enteros: ";
    cin >> a >> b;
    if (a == 0 || b == 0) {
        cout << "El MCM es: 0" << endl;
    } else {
        int mcm = abs((a / mcd(a, b)) * b);
        cout << "El MCM es: " << mcm << endl;
    }
    return 0;
}
