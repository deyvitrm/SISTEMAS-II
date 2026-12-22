#include <iostream>
#include <string>
using namespace std;

string invertirCadena(const string& s) {
    if (s.length() <= 1) return s;
    return invertirCadena(s.substr(1)) + s[0];
}

int main() {
    string texto;
    cout << "Ingrese una cadena de texto: ";
    getline(cin, texto);
    cout << "Cadena invertida: " << invertirCadena(texto) << endl;
    return 0;
}
