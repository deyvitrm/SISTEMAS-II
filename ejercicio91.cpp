#include <iostream>
using namespace std;

int main() {
    int x = 42;
    int* ptr = &x;

    cout << "Valor de la variable: " << *ptr << endl;
    cout << "Direccion de memoria: " << ptr << endl;
    return 0;
}
