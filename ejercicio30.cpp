#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));
    int secreto = rand() % 100 + 1;
    int intento;
    cout << "Adivina el numero secreto (entre 1 y 100):" << endl;
    do {
        cout << "Tu intento: ";
        cin >> intento;
        if (intento < secreto)
            cout << "El numero secreto es MAYOR." << endl;
        else if (intento > secreto)
            cout << "El numero secreto es MENOR." << endl;
    } while (intento != secreto);
    cout << "Felicidades! Adivinaste el numero " << secreto << "." << endl;
    return 0;
}
