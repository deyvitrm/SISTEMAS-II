#include <iostream>
#include <vector>
using namespace std;

void agregarSiNoExiste(vector<int>& destino, int val) {
    for (int x : destino) {
        if (x == val) return;
    }
    destino.push_back(val);
}

int main() {
    int n1, n2;
    cout << "Tamano del primer arreglo: "; cin >> n1;
    vector<int> a(n1);
    cout << "Elementos del primer arreglo: ";
    for (int i = 0; i < n1; i++) cin >> a[i];

    cout << "Tamano del segundo arreglo: "; cin >> n2;
    vector<int> b(n2);
    cout << "Elementos del segundo arreglo: ";
    for (int i = 0; i < n2; i++) cin >> b[i];

    vector<int> unionArr;
    for (int x : a) agregarSiNoExiste(unionArr, x);
    for (int x : b) agregarSiNoExiste(unionArr, x);

    cout << "Union sin repetidos: ";
    for (int x : unionArr) cout << x << " ";
    cout << endl;
    return 0;
}
