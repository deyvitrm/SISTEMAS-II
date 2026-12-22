#include <iostream>
using namespace std;

void intercambiar(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int x, y;
    cout << "Ingrese dos numeros enteros: ";
    cin >> x >> y;
    intercambiar(&x, &y);
    cout << "Despues del intercambio -> x: " << x << ", y: " << y << endl;
    return 0;
}
