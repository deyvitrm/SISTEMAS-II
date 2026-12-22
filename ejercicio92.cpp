#include <iostream>
using namespace std;

void duplicar(int* p) {
    *p = (*p) * 2;
}

int main() {
    int num;
    cout << "Ingrese un numero entero: ";
    cin >> num;
    duplicar(&num);
    cout << "Valor modificado (duplicado): " << num << endl;
    return 0;
}
