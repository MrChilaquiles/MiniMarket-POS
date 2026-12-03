#include "HistorialVentas.h"
#include <cstddef>

// Crea un nodo que apunta a una venta creada con new.
NodoVenta::NodoVenta(Venta *dato) {
    this->dato = dato;
    sig = NULL;
    ant = NULL;
}

// Regresa el apuntador a la venta.
Venta* NodoVenta::getDato() {
    return dato;
}

// Crea un historial vacio.
HistorialVentas::HistorialVentas() {
    primero = NULL;
    cursor = NULL;
}

// Libera cada venta y cada nodo.
HistorialVentas::~HistorialVentas() {
    while (primero != NULL) {
        NodoVenta *aux = primero;
        primero = primero->sig;
        delete(aux->getDato());
        delete(aux);
    }
    cursor = NULL;
}

// Indica si no hay tickets en el dia.
bool HistorialVentas::vacia() {
    return primero == NULL;
}

// Recorre hasta el ultimo nodo e inserta la venta al final.
void HistorialVentas::insertarFinal(Venta *v) {
    NodoVenta *nuevo = new NodoVenta(v);
    if (vacia()) {
        primero = nuevo;
        cursor = nuevo;
        return;
    }
    NodoVenta *aux = primero;
    while (aux->sig != NULL) {
        aux = aux->sig;
    }
    aux->sig = nuevo;
    nuevo->ant = aux;
}

// Coloca el cursor en el primer ticket.
void HistorialVentas::irAlPrimero() {
    cursor = primero;
}

// Coloca el cursor en el ultimo ticket.
void HistorialVentas::irAlUltimo() {
    cursor = primero;
    while (cursor != NULL && cursor->sig != NULL) {
        cursor = cursor->sig;
    }
}

// Avanza el cursor; false si ya esta en el ultimo.
bool HistorialVentas::siguiente() {
    if (cursor == NULL || cursor->sig == NULL) {
        return false;
    }
    cursor = cursor->sig;
    return true;
}

// Retrocede el cursor; false si ya esta en el primero.
bool HistorialVentas::anterior() {
    if (cursor == NULL || cursor->ant == NULL) {
        return false;
    }
    cursor = cursor->ant;
    return true;
}

// Regresa la venta donde esta el cursor (NULL si esta vacia).
Venta* HistorialVentas::getActual() {
    return (cursor == NULL) ? NULL : cursor->getDato();
}

// Regresa la suma de los totales de todos los tickets.
float HistorialVentas::totalVendido() {
    float suma = 0;
    for (NodoVenta *aux = primero; aux != NULL; aux = aux->sig) {
        suma += aux->getDato()->getTotal();
    }
    return suma;
}

// Regresa cuantos tickets hay.
int HistorialVentas::cantidadTickets() {
    int n = 0;
    for (NodoVenta *aux = primero; aux != NULL; aux = aux->sig) {
        n++;
    }
    return n;
}

// Regresa cuantas piezas de un producto se vendieron en todos los tickets.
int HistorialVentas::piezasVendidas(int codigo) {
    int suma = 0;
    for (NodoVenta *aux = primero; aux != NULL; aux = aux->sig) {
        suma += aux->getDato()->getItems().cantidadDe(codigo);
    }
    return suma;
}

// Regresa el primer nodo para recorrer la lista desde afuera.
NodoVenta* HistorialVentas::getPrimero() {
    return primero;
}
