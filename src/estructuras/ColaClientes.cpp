#include "ColaClientes.h"
#include <iostream>
#include <iomanip>

// Crea un nodo de la cola con un cliente.
NodoClienteFila::NodoClienteFila(ClienteFila dato) {
    this->dato = dato;
    sig = NULL;
}

// Regresa el cliente guardado en el nodo.
ClienteFila NodoClienteFila::getDato() {
    return dato;
}

// Crea una cola vacia.
ColaClientes::ColaClientes() {
    frente = NULL;
    final = NULL;
    contadorTurnos = 0;
    total = 0;
}

// Libera todos los nodos de la cola.
ColaClientes::~ColaClientes() {
    while (frente != NULL) {
        NodoClienteFila *aux = frente;
        frente = frente->sig;
        delete(aux);
    }
    final = NULL;
}

// Indica si no hay clientes formados.
bool ColaClientes::vacia() {
    return frente == NULL;
}

// Forma un cliente al final de la fila con el siguiente numero de turno.
void ColaClientes::encolar(string nombre, int folioMembresia) {
    contadorTurnos++;
    NodoClienteFila *nuevo = new NodoClienteFila(ClienteFila(contadorTurnos, nombre, folioMembresia));
    if (vacia()) {
        frente = nuevo;
    } else {
        final->sig = nuevo;
    }
    final = nuevo;
    total++;
}

// Saca al cliente del frente y lo regresa en salida; false si esta vacia.
bool ColaClientes::desencolar(ClienteFila &salida) {
    if (vacia()) {
        return false;
    }
    NodoClienteFila *aux = frente;
    salida = aux->getDato();
    frente = frente->sig;
    if (frente == NULL) {
        final = NULL;
    }
    delete(aux);
    total--;
    return true;
}

// Consulta al cliente del frente sin sacarlo.
bool ColaClientes::verFrente(ClienteFila &salida) {
    if (vacia()) {
        return false;
    }
    salida = frente->getDato();
    return true;
}

// Regresa cuantos clientes hay formados.
int ColaClientes::getTotal() {
    return total;
}

// Muestra la fila del frente al final.
void ColaClientes::mostrar() {
    if (vacia()) {
        cout << "\t!!! NO HAY CLIENTES EN LA FILA !!!\n";
        return;
    }
    cout << "  FRENTE\n";
    NodoClienteFila *aux = frente;
    while (aux != NULL) {
        ClienteFila c = aux->getDato();
        cout << "   Turno " << setw(3) << c.getTurno() << "  " << c.getNombre();
        if (c.tieneMembresia()) {
            cout << "  (membresia " << c.getFolioMembresia() << ")";
        }
        cout << "\n";
        aux = aux->sig;
    }
    cout << "  FINAL\n";
}
