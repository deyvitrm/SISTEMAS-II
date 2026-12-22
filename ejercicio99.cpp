#include <iostream>
using namespace std;

struct Nodo {
    int dato;
    Nodo* siguiente;
};

void insertarInicio(Nodo*& cabeza, int valor) {
    Nodo* nuevo = new Nodo{valor, cabeza};
    cabeza = nuevo;
}

void eliminarValor(Nodo*& cabeza, int valor) {
    if (!cabeza) return;
    if (cabeza->dato == valor) {
        Nodo* temp = cabeza;
        cabeza = cabeza->siguiente;
        delete temp;
        return;
    }
    Nodo* actual = cabeza;
    while (actual->siguiente && actual->siguiente->dato != valor) {
        actual = actual->siguiente;
    }
    if (actual->siguiente) {
        Nodo* temp = actual->siguiente;
        actual->siguiente = temp->siguiente;
        delete temp;
    }
}

void mostrarLista(Nodo* cabeza) {
    Nodo* actual = cabeza;
    while (actual) {
        cout << actual->dato << " -> ";
        actual = actual->siguiente;
    }
    cout << "NULL" << endl;
}

void liberarLista(Nodo*& cabeza) {
    while (cabeza) {
        Nodo* temp = cabeza;
        cabeza = cabeza->siguiente;
        delete temp;
    }
}

int main() {
    Nodo* cabeza = nullptr;
    insertarInicio(cabeza, 30);
    insertarInicio(cabeza, 20);
    insertarInicio(cabeza, 10);

    cout << "Lista inicial: ";
    mostrarLista(cabeza);

    eliminarValor(cabeza, 20);
    cout << "Despues de eliminar 20: ";
    mostrarLista(cabeza);

    liberarLista(cabeza);
    return 0;
}
